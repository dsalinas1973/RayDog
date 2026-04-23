#include "Vector.h"
#define MAX_LIGHTS 3
#define MAX_OBJECTS 100
#define EQN_EPS 1e-9
#define max(a,b) (((a) > (b)) ? (a) : (b))
#define min(a,b) (((a) < (b)) ? (a) : (b))
#define abs(a) (((a) < 0) ? (-a) : (a))
#define IsZero(x) ((x) > -EQN_EPS && (x) < EQN_EPS)
/*double abs(double number)
{
	if (number < 0)
		return -number;
	else
		return number;
}*/


///////////////////////////////////////////////////////////////////////////////
class CIntense
{
	public:
		CIntense();
		~CIntense();
	public:
		Vector3f* ReflectRay;
		Vector3f* RefractRay;
		Vector3f* Origin;
		Pixel 	  Refl_pixel;
		Pixel	  Refr_pixel;
		Vector3f* pixel;
		double	  RayLength;
};

CIntense::CIntense()
{
	ReflectRay = new Vector3f;
	RefractRay = new Vector3f;
	Origin = new Vector3f;
	pixel = new Vector3f;
}

CIntense::~CIntense()
{
	delete ReflectRay;
	delete RefractRay;
	delete Origin;
}


////////////////////////////////////////////////////////////////////////////////

// CLIGHT CLASS
class CLight
{
public:
	CLight();
	~CLight();
public:
	Vector3f m_Pixel[MAX_LIGHTS];	// holds color of the light
	Vector3f m_Light[MAX_LIGHTS];   // the cords. of the lights.
	int 	 m_Ii[MAX_LIGHTS];	// holds the intensity of each light.
	int 	 m_Num;			// holds number of light sources
};

CLight::CLight()
{
	m_Num = 0;
}

CLight::~CLight()
{
}

double dot(Vector3f* A, Vector3f* B);


// CSphere class derived from CObject

class CSphere
{
public:
	CSphere();
	~CSphere();
// Implimentation
public:
	int Find_intersection(Vector3f* Origin, Vector3f* Direction);
	int Inside(Vector3f* RayOrigin);
	int Close(Vector3f* RayOrigin);
public:
	Vector3f m_Center;
	int m_Radius;
	int m_Radius_Sqr;
	Vector3f* I_Point;		// intersection point
	Vector3f* N_Point;		// normal of that point
	Vector3f m_RefractRay;
	Vector3f m_ReflectRay;
	double m_Light_refracted;
	double m_Light_reflected;
	double m_RayLength;
};

/////////////////////////////////////////////////////////////////////////
// Constructor

CSphere::CSphere()
{
	I_Point = new Vector3f;
	N_Point = new Vector3f;		
}
//////////////////////////////////////////////////////////////////////////
// Destructor

CSphere::~CSphere()
{
}
//////////////////////////////////////////////////////////////////////////
// Find_Intersection( )
int CSphere::Find_intersection(Vector3f* RayOrigin, Vector3f* RayDir)
{
	
	// both RayDirVector and RayOrigin vectors must be normalized.
	// and assume we are sure the ray's origin is not inside the sphere.
	// use the formula OC = m_Center - RayOrigin, if OC^2 < m_Radius^2 then it is inside the sphere.
	// if OC^2 >= m_Radius^2 then the origin is on or outside the sphere.
	
	// AND we need to calculate the closest point on the ray to the sphere's center.
	// Tca = OC dot RayDir.
	// if Tca < 0 then the center of the sphere lies behind the (ray's) origin.  and if the ray
	// originates outside the sphere, it is pointing away, and doesn't hit it.
	// if Tca > 0 it points towards the sphere.
	
	double A;
	double B;
	double C;
	double t1;
	double t0;
	double t;
	Vector3f tempV;
	char shit;

	A = pow(RayDir->x,2) + pow(RayDir->y,2)+ pow(RayDir->z,2);

	B = 2 * (RayDir->x * (RayOrigin->x - m_Center.x) +
	    RayDir->y * (RayOrigin->y - m_Center.y) +
	    RayDir->z * (RayOrigin->z - m_Center.z));
		
		
	C = pow((RayOrigin->x - m_Center.x),2) +
	    pow((RayOrigin->y - m_Center.y),2) +
	    pow((RayOrigin->z - m_Center.z),2) - m_Radius_Sqr;
	
	/*C = pow(m_Center.x,2) + pow(m_Center.y,2) + pow(m_Center.z,2) +
	    pow(RayOrigin->x,2) + pow(RayOrigin->y,2) + pow(RayOrigin->z,2) +
	    2*(-(m_Center.x*RayOrigin->x) - (m_Center.y*RayOrigin->y) - (m_Center.z*RayOrigin->z) -
	    m_Radius_Sqr);*/
		

	double discr = (pow(B,2) - (4 * C));		
	
	if (discr >= 0)
	{
		t0 = (- B - sqrt(discr)) / 2;
		
		/*if (t0 <= 0)
		{
			cerr << "Using T1 !!!!\n";
			t1 = (-B + sqrt(discr)) / 2;
			if (t1 >= 0)
				t = (double)t1;
			else
				return 0;				
		}
		else*/
		
		//t1 = (-B + sqrt(discr)) / (2 * A);
		//if (t0 <= t1)		
		//	t = t0;
		//else
		//	t = (double)t1;
		if (t0 <= 0.0001)
		{
			t1 = (-B + sqrt(discr)) / 2;
			if (t1 <= 0.0001)			
				return 0;
			else
				t = t1;
		}
		else
			t = t0;
					
		I_Point->x = (RayOrigin->x + (RayDir->x * t));
		I_Point->y = (RayOrigin->y + (RayDir->y * t));
		I_Point->z = (RayOrigin->z + (RayDir->z * t));

		m_RayLength = sqrt(pow(I_Point->x - RayOrigin->x,2) +
				   pow(I_Point->y - RayOrigin->y,2) +
				   pow(I_Point->z - RayOrigin->z,2));
		if (m_RayLength == 0)
			return 0;				
		//if (Inside(RayOrigin) == 0)
		//	return 0;
		
		N_Point->x = (I_Point->x - m_Center.x) / m_Radius;
		N_Point->y = (I_Point->y - m_Center.y) / m_Radius;
		N_Point->z = (I_Point->z - m_Center.z) / m_Radius;
			
		//if (N_Point->z > 0)
		//	return 0;
		
		tempV.x = 2*RayDir->x;
		tempV.y = 2*RayDir->y;
		tempV.z = 2*RayDir->z;
				
		double tempf = dot(&tempV,RayDir);
				
		m_ReflectRay.x = (tempf * N_Point->x) - RayDir->x;
		m_ReflectRay.y = (tempf * N_Point->y) - RayDir->y;
		m_ReflectRay.z = (tempf * N_Point->z) - RayDir->z;
				
		if (m_Light_refracted != 0)
		{
			double n = 1 / m_Light_refracted;
					
			double c1 = - (dot(RayDir,N_Point));
			double c2 = sqrt(1 - pow(n,2) * (1 - c1));
					
			m_RefractRay.x = (RayDir->x + (c1 + sqrt(pow(n,2) - 1 + pow(c2,2))*N_Point->x)) / n;
			m_RefractRay.y = (RayDir->y + (c1 + sqrt(pow(n,2) - 1 + pow(c2,2))*N_Point->y)) / n;
			m_RefractRay.z = (RayDir->z + (c1 + sqrt(pow(n,2) - 1 + pow(c2,2))*N_Point->z))/ n;
		}		
		return 1;
	}
	else	
	{
		////cerr << "Ray misses !!\n";
		return 0;
	}
		
}

int CSphere::Close(Vector3f* RayOrigin)
{
	if ((abs(RayOrigin->x - I_Point->x) < 10) &&
	    (abs(RayOrigin->y - I_Point->y) < 10) &&
	    (abs(RayOrigin->z - I_Point->z) < 10))
	    {
	    	cerr << "And to CLOSE ......\n";
		return 0;
		}
	else
		{
		cerr << '\n';
		return 1;
		}
		
}

int CSphere::Inside(Vector3f* RayOrigin)
{
	if (((RayOrigin->x <= (m_Center.x + m_Radius)) &&
	    (RayOrigin->x >= (m_Center.x - m_Radius))) ||
	    ((RayOrigin->y <= (m_Center.y + m_Radius)) &&
	    (RayOrigin->y >= (m_Center.y - m_Radius))) ||
	    ((RayOrigin->z <= (m_Center.z + m_Radius)) &&
	    (RayOrigin->z >= (m_Center.z - m_Radius))))
	    {
//	    	cerr << "INSIDE !!!!!!!!!";
		return 0;
		}
	else
		return 1;
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////



typedef struct two_point_tag
{
	double points[2][3];
}Two_cord_Points;

typedef struct three_point_tag
{
	double points[3][3];
}Three_cord_Points;


class CPrism
{
	public:
		CPrism();
		~CPrism();
			
		Vector3f I_Point;
		int m_A,m_B,m_C,m_D;
		Vector3f m_Max,m_Min;
		Vector3f m_Points[3];		
		Vector3f P_n;
		Vector2i I_Point2;
		Vector2i UVPoints[3];
		double Two_I_Point[2];
		Vector3f m_RefractRay;
		Vector3f m_ReflectRay;
		double m_Light_refracted;
		double m_Light_reflected;
		double m_RayLength;
		CSphere* BoundSphere;	// holds bounding sphere
		
	public:
		void GetCoefficients(int x1, int y1, int z1, int x2, int y2, int z2, int x3, int y3, int z3);
		int Find_intersection(Vector3f* RayDir, Vector3f* RayOrigin);
		int GetDom(Vector3f P_n);
		void remove_cord(int which);
		void TranslateToI_Point();
		int SetSH(Vector2i*  UVPoints);
		int SetNSH(double nextV);
		//double abs(double);
		void ShowUV(Vector2i*);
		int BoundingBox(Vector3f* RayOrigin, Vector3f* RayDir, Vector3f m_Max, Vector3f m_Min);
		int CheckBounds();
};

CPrism::CPrism()
{
	BoundSphere = new CSphere;
}

void CPrism::GetCoefficients(int x1, int y1, int z1, int x2, int y2, int z2, int x3, int y3, int z3)
{

	m_A = y1*(z2 - z3) + y2*(z3 - z1) + y3*(z1 - z2);
	m_B = z1*(x2 - x3) + z2*(x3 - x1) + z3*(x1 - x2);
	m_C = x1*(y2 - y3) + x2*(y3 - y1) + x3*(y1 - y2);
	m_D = -x1*(y2*z3 - y3*z2) - x2*(y3*z1 - y1*z3) - x3*(y1*z2 - y2*z1);		
}

int CPrism::Find_intersection(Vector3f* RayOrigin, Vector3f* RayDir)
{

	//p 100 100 100 200 100 100 150 200 100
	//255 0 0 90 0.4 0.28 7
	
	// we are going to use the formula t = -(P_n . R_o + D)/(P_n . R_d)
	// first we calulate the denom. (P_n . R_d). if it is = 0, the ray
	// is parallel to theplane ~> it doesn't hit it!.
	// if it is > 0, the normal of theplane is pointing away form the ray,
	// i.e. we are hitting the backside of the plane! that's OK though.
	// now we can calulate the rest.
	// if t < 0, the ray's origin is behind the plane and is pointing away!
	// else calulate the intersection point ...
	
	// we must store, as a member variable, the normal for the plane P_n
	
	/*p 50 0 50 200 0 150 150 200 100
	  255 0 0 90 0.4 0.28 7
	
	  p 50 0 50 250 0 50 200 0 150
	  0 255 0 90 0.4 0.28 7*/
	
	double currentU;
	double currentV;
	double nextU;
	double nextV;
	Vector3f tempV;
	char shit;
	int NC = 0;

/*	p 300 150 350 200 100 100 200 200 150
255 255 255 0.5 0.01 0.01 0.5 0.01 0.01 0.7 8.0 0.0
p 200 100 100 100 150 350 200 200 150
255 255 255 0.5 0.01 0.01 0.5 0.01 0.01 0.7 8.0 0.0

*/

		
	//cerr << "In Prism Find_intersection\n";
	//cerr << "In Prism object, m_Max.x = "<<m_Max.x<<'\n';	
	
	//if (BoundingBox(RayOrigin,RayDir,m_Max,m_Min) == 0)	
	if (NC == 0)
	{
		//cerr << "now we check the ray against the plane ...\n";
		P_n.x = m_A;
		P_n.y = m_B;
		P_n.z = m_C;
	
		tempV.x = P_n.x;
		tempV.y = P_n.y;
		tempV.z = P_n.z;
	

	  	  // here we are calulating the denominator for the big T function. (see above)	
		double denom;
		denom = dot(RayDir,&tempV);
	
		if (denom == 0) return 0;
		  //cerr << "The ray is parallel to the plane, not hit!\n";
		else
		{		
			double t = (-((double)dot(&tempV,RayOrigin) + m_D) / denom);
		
			if (t < 0) return 0;
				//cerr << "The ray does not hit the plane\n";
			else
			{
			 	  // The ray does hit the "PLANE", but does it hit the polygon?
			
				  // here we are getting the intersection point in 3D space.		
				
				I_Point.x = RayOrigin->x + RayDir->x * t;
				I_Point.y = RayOrigin->y + RayDir->y * t;
		  		I_Point.z = RayOrigin->z + RayDir->z * t;
		  		
		  		m_RayLength = sqrt(pow(I_Point.x - RayOrigin->x,2) +
				   		   pow(I_Point.y - RayOrigin->y,2) +
				   		   pow(I_Point.z - RayOrigin->z,2));
				//if (CheckBounds() == 0)
				//	return 0;
	  	
  			//		  	
  			// OK now we check if the intersection point is in the polygon!!!
  			// Hold on to your pants! This is *REALLY* ugly!
  			// But, it works! (i think) I got the algo. from pg. 56 in that small old book.
  			//
			
			//cerr << "HOLD ON TA YER PANTS ! HERE WE GO .........\n";
			// find the largest coord. value ie. x, y, or z.
			
				int dominant = GetDom(P_n);
			
			//cerr << "I_Point = "<<I_Point.x<<' '<<I_Point.y<<' '<<I_Point.z<<'\n';
			
			// now remove that coord. from all the points in the triangle
			  	
			 // cerr << "After Translation ! ...\n m_Points are:\n";
			//cerr <<m_Points[0].x<<' '<<m_Points[0].y<<' '<<m_Points[0].z<<'\n';
			//cerr <<m_Points[1].x<<' '<<m_Points[1].y<<' '<<m_Points[1].z<<'\n';
			//cerr <<m_Points[2].x<<' '<<m_Points[2].y<<' '<<m_Points[2].z<<'\n';
			
				remove_cord(dominant);
				
				TranslateToI_Point();
			// cerr << "UVPoints[0] = "<<UVPoints[0].u<<' '<<UVPoints[0].v<<'\n';
			//cerr << "this is the UVCords after removing a cord\n";
			//ShowUV(UVPoints);		
			//cerr <<"I_Point2 ="<<I_Point2.u<<' '<<I_Point2.v<<'\n';
			
			// now scale the UV cordinates to the I_Point.
			
			//cin >> shit;
				NC = 0;
				int SH = SetSH(UVPoints);
				int NSH;
			
				for (int count = 0; count <= 2; count++)
				{
					currentU = UVPoints[count].u;
					currentV = UVPoints[count].v;
					if (count == 2)
					{	nextU = UVPoints[0].u;
						nextV = UVPoints[0].v;
					}
					else
					{
						nextU = UVPoints[count+1].u;
						nextV = UVPoints[count+1].v;						
					}
				
					//cerr << "currentU = "<<currentU<<"currentV = "<<currentV<<'\n';
					NSH = SetNSH(nextV);
						
					if (SH != NSH) // we are crossing the U axis!
					{
						if ((currentU > 0) && (nextU > 0))					
							NC++;
						else
						{
							if ((currentU > 0) || (nextU > 0))
						     		if ((currentU - (currentV * (nextU-currentU)/(nextV -currentV))) > 0)
									NC++;
						}
					}
					SH = NSH;
				}
				double tempf;
				if (((tempf = NC%2) != 0) && (NC != 0 )) //it is even  !!!
				{
					//cerr << "NC = "<< NC <<'\n';
					//cerr << "UV Points are :\n";
					//ShowUV(UVPoints);
					//cerr << "Points are:\n";
					//cerr <<m_Points[0].x<<' '<<m_Points[0].y<<' '<<m_Points[0].z<<'\n';
					//cerr <<m_Points[1].x<<' '<<m_Points[1].y<<' '<<m_Points[1].z<<'\n';
					//cerr <<m_Points[2].x<<' '<<m_Points[2].y<<' '<<m_Points[2].z<<'\n';
					//cerr <<"I_Point ="<<I_Point.x<<' '<<I_Point.y<<' '<<I_Point.z<<'\n';

					//cin >> shit;
					return 1;
				}
				//cout << "Ray does not intersect polygon!\n";
				else
				{	//cerr << "Intersection Point = ("<<I_Point.x<<','<<I_Point.y<<','<<I_Point.z<<")\n";
					//cerr << "NC = "<<NC<<'\n';
					//cin >> shit;	
					return 0;
				}
			}
		}
	}
	else	
		
	//cerr << "NC = "<< NC <<'\n';
	return 1;
}

void CPrism::ShowUV(Vector2i* shit)
{
	for (int i = 0;i<= 2; i++)
	{
		cerr << shit[i].u<<' ';
		cerr << shit[i].v<<'\n';
	}
}
		
int CPrism::GetDom(Vector3f P_n)
{
	if ((abs(P_n.x) >= abs(P_n.y)) && (abs(P_n.x) >= abs(P_n.z)))
		return 0;
	else
		if ((abs(P_n.y) >= abs(P_n.x)) && (abs(P_n.y) >= abs(P_n.z)))
			return 1;
		else
			if ((abs(P_n.z) >= abs(P_n.x)) && (abs(P_n.z) >= abs(P_n.y)))
				return 2;
return 1;
}


void CPrism::remove_cord(int which)
{
	
	for (int count = 0; count < 3; count++)
	{
		if (which == 0)
		{
			UVPoints[count].u = (short)m_Points[count].y;
			UVPoints[count].v = (short)m_Points[count].z;
		}
		else
			if (which == 1)
			{
				UVPoints[count].u = (short)m_Points[count].x;
				UVPoints[count].v = (short)m_Points[count].z;	
			}
			else
				if (which == 2)
				{
					UVPoints[count].u = (short)m_Points[count].x;
					UVPoints[count].v = (short)m_Points[count].y;	
				}
	}
	
	if (which == 0)
	{
		I_Point2.u = (short)I_Point.y;
		I_Point2.v = (short)I_Point.z;
	}
	else
	{
		if (which == 1)
		{	
			I_Point2.u = (short)I_Point.x;
			I_Point2.v = (short)I_Point.z;
		}
		else
		{
			if (which == 2)
			{	
				I_Point2.u = (short)I_Point.x;
				I_Point2.v = (short)I_Point.y;
			}
		}
	}	
//	cerr <<"In remove_cord ...\n";
//	ShowUV(&result[0]);
//	return &result[0];
}

void CPrism::TranslateToI_Point()
{
	for (int count = 0; count < 3; count++)
	{
		UVPoints[count].u -= I_Point2.u;
		UVPoints[count].v -= I_Point2.v;
		
		//m_Points[count].x -= I_Point.x;
		//m_Points[count].y -= I_Point.y;
		//m_Points[count].x -= I_Point.z;
	}
}		

int CPrism::SetSH(Vector2i*  UVPoints)
{
	if (UVPoints[0].v < 0)
		return -1;
	else
		return 1;
}

int CPrism::SetNSH(double nextV)
{
	if (nextV < 0)
		return -1;
	else
		return 1;
}	

int CPrism::CheckBounds()
{
	if ((I_Point.x < m_Min.x) || (I_Point.x > m_Max.x))
		return 0;
	if ((I_Point.y < m_Min.y) || (I_Point.y > m_Max.y))
		return 0;
	if ((I_Point.z < m_Min.z) || (I_Point.z > m_Max.z))
		return 0;
}
int CPrism::BoundingBox(Vector3f* RayOrigin, Vector3f* RayDir, Vector3f m_Max, Vector3f m_Min)
{

return 1;	
}

//////////////////////////////////////////////////////////////////////////////////////


class CChecker
{
public:
	CChecker();
	int Find_intersection(Vector3f* RayOrigin, Vector3f* RayDir);	
	
	Vector3f N_Point;
	Vector3f I_Point;
	double	 m_RayLength;
};

CChecker::CChecker()
{

}
int CChecker::Find_intersection(Vector3f* RayOrigin, Vector3f* RayDir)
{	
	int hit = 0; // be pessimistic!		

	//cerr << "Checking Checker Board ...\n";		
	int x1 = 0;
	int y1 = -100;
	int z1 = 0;
	int x2 = 0;
	int y2 = -100;
	int z2 = 500;
	int x3 = 500;
	int y3 = -100;
	int z3 = 500;

	double A = y1*(z2 - z3) + y2*(z3 - z1) + y3*(z1 - z2);
	double B = z1*(x2 - x3) + z2*(x3 - x1) + z3*(x1 - x2);
	double C = x1*(y2 - y3) + x2*(y3 - y1) + x3*(y1 - y2);
	double D = -x1*(y2*z3 - y3*z2) - x2*(y3*z1 - y1*z3) - x3*(y1*z2 - y2*z1);	

	N_Point.x = A;
	N_Point.y = B;
	N_Point.z = C;
	
	double Vd = dot(&N_Point,RayDir);
	//cerr << "Vd = " << Vd << '\n';
	if ((Vd != 0) && (Vd <= 0))
	{
		double Vo = -(dot(&N_Point,RayOrigin) + D);
		double t = Vo/Vd;
		
		if (t > 0)
		{			
			I_Point.x = (RayOrigin->x + RayDir->x * t);
			I_Point.y = (RayOrigin->y + RayDir->y * t);
			I_Point.z = (RayOrigin->z + RayDir->z * t);
			
			m_RayLength = sqrt(pow(I_Point.x - RayOrigin->x,2) +
				           pow(I_Point.y - RayOrigin->y,2) +
				           pow(I_Point.z - RayOrigin->z,2));
			
			if (m_RayLength == 0)
				return 0;
				
			//int tempi = (int)I_Point.x;
			//int temp = (int)I_Point.z;
			
			if (((I_Point.x < 1000) && (I_Point.z < 1000)) && ((I_Point.x > -1000) && (I_Point.z >-1000)))
			{
				
				hit = 1;
			}
			
		}
				
	}				    		
	return hit;
}

////////////////////////////////////////////////////////////////////////////////

class CCylinder
{
public:
	Vector3f m_Center;
	Vector3f I_Point;
	Vector3f N_Point;
	double X_Rad,Z_Rad;
	double YMin,YMax;
	double m_RayLength;
	CSphere* BoundSphere;		// bounding sphere for cylinder
	
	
public:
	CCylinder();
	int Find_intersection(Vector3f* RayOrigin, Vector3f* RayDir);
	void SetNormal();
};

CCylinder::CCylinder()
{	
	BoundSphere = new CSphere;	
}

int CCylinder::Find_intersection(Vector3f* RayOrigin, Vector3f* RayDir)
{
	double a,b,c;
	double temp1,deter,t,t1,t2;
	int Hit = 0;
	//YMin = 0;
	//YMax = 30;
	
	temp1 = pow(X_Rad,2) * pow(Z_Rad,2);
	
	a = (pow(RayDir->x,2)*pow(Z_Rad,2) + pow(RayDir->z,2)*pow(X_Rad,2)) / temp1;
	
	b = (2*RayDir->x*pow(Z_Rad,2)*(RayOrigin->x - m_Center.x) +
	     2*RayDir->z*pow(X_Rad,2)*(RayOrigin->z - m_Center.z)) / temp1;
	
	c = ((pow(RayOrigin->x,2) * pow(Z_Rad,2) -
	      2 * RayOrigin->x * m_Center.x * pow(Z_Rad,2) +
	      pow(m_Center.x,2) * pow(Z_Rad,2) +
	      pow(RayOrigin->z,2) * pow(X_Rad,2) -
	      2 * RayOrigin->z * m_Center.z * pow(X_Rad,2) +
	      pow(m_Center.z,2) * pow(X_Rad,2) -
	      temp1)) / (temp1);
	
	deter = pow(b,2) - (4 * a * c);
	
	if (deter < 0)
	{
		//cerr << "determinant is < 0\n";
		return 0;
	}
		
	t1 = (-b - sqrt(deter))/(2*a);
	t2 = (-b + sqrt(deter))/(2*a);
	
	t = min(t1,t2);
	
	if (t < 0.00001)
	{
		return 0;
	}	
		
	I_Point.y = RayOrigin->y + (RayDir->y * t);
	if (I_Point.y > YMax)
	{		
		if (RayOrigin->y < YMax) // looking upwards!
			return 0;
		else		 	
	 	{
	 		//cerr << "I can see the top!!\n";
	 		t = max(t1,t2);
	 		I_Point.y = RayOrigin->y + (RayDir->y * t); 		
	 		if (I_Point.y <= YMax)
	 		{
	 			//cerr << "I can see the inside!\n";
	 			I_Point.x = RayOrigin->x + (RayDir->x * t);
				I_Point.z = RayOrigin->z + (RayDir->z * t);
				N_Point.x = -(I_Point.x - m_Center.x);
				N_Point.y = 0;
				N_Point.z = -(I_Point.z - m_Center.z);
				m_RayLength = sqrt(pow(I_Point.x - RayOrigin->x,2) +
 				  			   pow(I_Point.y - RayOrigin->y,2) +
				   			   pow(I_Point.z - RayOrigin->z,2));
				return 1;
	 		}
	 		else
	 			return 0;
	 	}
	}	 			 			
	else if (I_Point.y < YMin)  // looking upwards !
	{
	 	if (RayOrigin->y > YMin)
	 		return 0;			 	
		else
		{	
			t = max(t1,t2);
	 		I_Point.y = RayOrigin->y + (RayDir->y * t); 		
	 		if (I_Point.y >= YMin)
	 		{
	 			I_Point.x = RayOrigin->x + (RayDir->x * t);
				I_Point.z = RayOrigin->z + (RayDir->z * t);
				N_Point.x = -(I_Point.x - m_Center.x);
				N_Point.y = 0;
				N_Point.z = -(I_Point.z - m_Center.z);
				m_RayLength = sqrt(pow(I_Point.x - RayOrigin->x,2) +
 						   pow(I_Point.y - RayOrigin->y,2) +
						   pow(I_Point.z - RayOrigin->z,2));
				return 1;
	 		}
	 		else
	 			return 0;
	 	}
	}
	else
	{
		I_Point.x = RayOrigin->x + (RayDir->x * t);
		I_Point.z = RayOrigin->z + (RayDir->z * t);
		N_Point.x = I_Point.x - m_Center.x;
		N_Point.y = 0;
		N_Point.z = I_Point.z - m_Center.z;
		m_RayLength = sqrt(pow(I_Point.x - RayOrigin->x,2) +
 				   pow(I_Point.y - RayOrigin->y,2) +
				   pow(I_Point.z - RayOrigin->z,2));
		return 1;	 	
	}
}
		
void CCylinder::SetNormal()
{
	//cerr << "Setting the normal\n";
	if (I_Point.y >= YMax)
	{
		N_Point.x = N_Point.z = 0;
		N_Point.y = 1;
	}
	else if (I_Point.y <= YMin)
	{
		N_Point.x = N_Point.z = 0;
		N_Point.y = -1;
	}
	else
	{
		N_Point.x = I_Point.x - m_Center.x;
		N_Point.y = 0;
		N_Point.z = I_Point.z - m_Center.z;
	}
}	


////////////////////////////////////////////////////////////////////////////////
/// CTorus class
class CTorus
{
	public:
		Vector3f m_Center;	// center of torus
		double m_MajRadius;	// major radius of torus
		double m_MinRadius;	// minor radius of torus
		double m_NormRadius;	// minor radius normal to the x-z plane
		Vector3f* I_Point;	// intersection point
		Vector3f* N_Point;
		double m_RayLength;
		CSphere* BoundSphere;	// holds bounding sphere
   double M_PI;
	public:
		CTorus();
		~CTorus();
	public:
		int Find_intersection(Vector3f* Origin, Vector3f* Direction);
		int SolveQuartic(double c[5], double s[4]);
		int SolveCubic(double c[4], double s[3]);
		int SolveQuadric(double c[3],double s[2]);
		Vector3f* Translate(Vector3f* vector);
};

CTorus::CTorus()
{
	BoundSphere = new CSphere;
	I_Point = new Vector3f;		// intersection point
	N_Point = new Vector3f;
   M_PI = 3.14152;
	
	
}

CTorus::~CTorus()
{
}

int CTorus::Find_intersection(Vector3f* Origin, Vector3f* Direction)
{
	double p, a0, b0;		// related constants
	double f, l, v, g, q, m, u;	//ray dependent terms
	double c[5];			// quartic coefficients
	Vector3f* NOrigin;		// normalized origin
	Vector3f* vector;
	double s[4];			// holds roots
	int roots = 0;
	double t = 1000000;
	double dist;
	char shit;
	//Vector3f* NewDir = new Vector3f;
	//Vector3f* NewOrg = new Vector3f;
	
	////OldDir.x = Direction->x;
	//OldDir.y = Direction->y;
	//OldDir.z = Direction->z;
	
	 p = pow(m_MinRadius,2) / pow(m_NormRadius,2);
	a0  = 4 * pow(m_MajRadius,2);
	b0  = pow(m_MajRadius,2) - pow(m_MinRadius,2);
	
	
	//Origin = Translate(Origin);
	
	//NewOrg->x = Origin->z*m_MinRadius - m_Center.x;
	//NewOrg->y = Origin->x*m_MinRadius + m_NormRadius*Origin->y +
	//	    Origin->z*(m_MinRadius*m_NormRadius) - m_Center.y;
	//NewOrg->z = Origin->z*m_NormRadius - m_Center.z;
	
	
	//Direction = Translate(Direction);
	//NewDir->x = Direction->z*m_MinRadius - m_Center.x;
	//NewDir->y = Direction->x*m_MinRadius + m_NormRadius*Direction->y +
	//      Direction->z*(m_MinRadius*m_NormRadius) - m_Center.y;
	//NewDir->z = Direction->z*m_NormRadius - m_Center.z;
	
	
	//cerr << "direction = "<<Direction->x<<' '<<Direction->y<<' '<<Direction->z<<'\n';
	//cerr << "origin = "<<Origin->x<<' '<<Origin->y<<' '<<Origin->z<<'\n';
	// calculate the constants related to the torus
	
	// compute ray dependent terms
	
	f = 1 - pow(Direction->y,2);
	g = f + (p * pow(Direction->y,2));
	l = 2 * ((Origin->x * Direction->x) + (Origin->z * Direction->z));
	v = pow(Origin->x ,2) + pow(Origin->z,2);
	q = a0 / pow(g,2);
	m = (l + (2 * p * Origin->y * Direction->y )) / g;
	u = (v + (p * pow(Origin->y,2)) + b0) / g;
	
	//cerr << "f = " << f << " g = " << g << " l = " << l << " v = " << v << " q = " << q << " m = " <<m << " u = " << u <<'\n';
	//cerr << "p = " << p << " a0 = " << a0 << " b0 = " << b0 << '\n';
	// compute the coefficients of the quartic
	c[4] = 1;
	c[3] = 2 * m;
	c[2] = pow(m,2) + (2 * u) - (q * f);
	c[1] = (2 * m * u) - (q * l);
	c[0] = pow(u,2) - (q * v);
	
	//call the solve quartic function
	//cerr << "BEFORE c[0] " << c[0] << " c[1] " << c[1] << " c[2] " << c[2] << " c[3] " << c[3] << " c[4] " << c[4] <<"\n";
	//cin >> shit;
	roots = SolveQuartic(c, s);
	
	//cerr << "roots = "<< roots << '\n';
	
	if(roots == 0)
	{
		//cerr << "roots = 0\n";
		return 0;
	}
	
	for(int i = 0; i < roots; i++)
	  if(s[i] > 0.00001)
	     if(s[i] < t)
	       t = s[i];
	
	
	 //cerr << "t = " << t<<'\n';
	 if(t < 0.00001)
	 	return 0;
	 else
	 {
	 	//cerr << "Got a hit!\n";
		//dist = t;
		I_Point->x = Origin->x + Direction->x * t;
		I_Point->y = Origin->y + Direction->y * t;
		I_Point->z = Origin->z + Direction->z * t;

		m_RayLength = sqrt(pow(I_Point->x - Origin->x,2) +
 						   pow(I_Point->y - Origin->y,2) +
						   pow(I_Point->z - Origin->z,2));
				
		// calculate normal
		dist = sqrt(pow(I_Point->x,2) + pow(I_Point->z,2));
		double XM = m_MajRadius * I_Point->x / dist;
		double ZM = m_MajRadius * I_Point->z / dist;
		
		N_Point->x = (I_Point->x - XM); //-(m_MajRadius * (I_Point->x / dist));
		N_Point->y =( I_Point->y); //-(Origin->y - I_Point->y);
		N_Point->z = (I_Point->z - ZM); //-( m_MajRadius * I_Point->z / dist);	
		return 1;
	}		
}

Vector3f* CTorus::Translate(Vector3f* vector)
{
	vector->x = vector->z*m_MinRadius - m_Center.x;
	vector->y = vector->x*m_MinRadius + m_NormRadius*vector->y +
		    vector->z*(m_MinRadius*m_NormRadius) - m_Center.y;
	vector->z = vector->z*m_NormRadius - m_Center.z;
	return vector;
}

/*#ifdef NOCBRT*/
#define     cbrt(x)     ((x) > 0.0 ? pow((double)(x), 1.0/3.0) :  ((x) < 0.0 ? -pow((double)-(x), 1.0/3.0) : 0.0))
/*#endif*/

int CTorus::SolveQuadric(double c[ 3 ],double s[ 2 ])
{
    double p, q, D;

    /* normal form: x^2 + px + q = 0 */

    p = c[ 1 ] / (2 * c[ 2 ]);
    q = c[ 0 ] / c[ 2 ];

    D = p * p - q;

    if (IsZero(D))
    {
	s[ 0 ] = - p;
	return 1;
    }
    else if (D < 0)
    {
	return 0;
    }
    else if (D > 0)
    {
	double sqrt_D = sqrt(D);

	s[ 0 ] =   sqrt_D - p;
	s[ 1 ] = - sqrt_D - p;
	return 2;
    }
}


int CTorus::SolveCubic(double c[ 4 ], double s[ 3 ])
{
    int     i, num;
    double  sub;
    double  A, B, C;
    double  sq_A, p, q;
    double  cb_p, D;

    /* normal form: x^3 + Ax^2 + Bx + C = 0 */

    A = c[ 2 ] / c[ 3 ];
    B = c[ 1 ] / c[ 3 ];
    C = c[ 0 ] / c[ 3 ];

    /*  substitute x = y - A/3 to eliminate quadric term:
	x^3 +px + q = 0 */

    sq_A = A * A;
    p = 1.0/3 * (- 1.0/3 * sq_A + B);
    q = 1.0/2 * (2.0/27 * A * sq_A - 1.0/3 * A * B + C);

    /* use Cardano's formula */

    cb_p = p * p * p;
    D = q * q + cb_p;

    if (IsZero(D))
    {
	if (IsZero(q)) /* one triple solution */
	{
	    s[ 0 ] = 0;
	    num = 1;
	}
	else /* one single and one double solution */
	{
	    double u = cbrt(-q);
	    s[ 0 ] = 2 * u;
	    s[ 1 ] = - u;
	    num = 2;
	}
    }
    else if (D < 0) /* Casus irreducibilis: three real solutions */
    {
	double phi = 1.0/3 * acos(-q / sqrt(-cb_p));
	double t = 2 * sqrt(-p);

	s[ 0 ] =   t * cos(phi);
	s[ 1 ] = - t * cos(phi + M_PI / 3);
	s[ 2 ] = - t * cos(phi - M_PI / 3);
	num = 3;
    }
    else /* one real solution */
    {
	double sqrt_D = sqrt(D);
	double u = cbrt(sqrt_D - q);
	double v = - cbrt(sqrt_D + q);

	s[ 0 ] = u + v;
	num = 1;
    }

    /* resubstitute */

    sub = 1.0/3 * A;

    for (i = 0; i < num; ++i)
	s[ i ] -= sub;

    return num;
}


int CTorus::SolveQuartic(double c[ 5 ], double s[ 4 ])
{
    double  coeffs[ 4 ];
    double  z, u, v, sub;
    double  A, B, C, D;
    double  sq_A, p, q, r;
    int     i, num;

    /* normal form: x^4 + Ax^3 + Bx^2 + Cx + D = 0 */

    A = c[ 3 ] / c[ 4 ];
    B = c[ 2 ] / c[ 4 ];
    C = c[ 1 ] / c[ 4 ];
    D = c[ 0 ] / c[ 4 ];

    /*  substitute x = y - A/4 to eliminate cubic term:
	x^4 + px^2 + qx + r = 0 */

    sq_A = A * A;
    p = - 3.0/8 * sq_A + B;
    q = 1.0/8 * sq_A * A - 1.0/2 * A * B + C;
    r = - 3.0/256*sq_A*sq_A + 1.0/16*sq_A*B - 1.0/4*A*C + D;

    if (IsZero(r))
    {
	/* no absolute term: y(y^3 + py + q) = 0 */

	coeffs[ 0 ] = q;
	coeffs[ 1 ] = p;
	coeffs[ 2 ] = 0;
	coeffs[ 3 ] = 1;

	num = SolveCubic(coeffs, s);

	s[ num++ ] = 0;
    }
    else
    {
	/* solve the resolvent cubic ... */

	coeffs[ 0 ] = 1.0/2 * r * p - 1.0/8 * q * q;
	coeffs[ 1 ] = - r;
	coeffs[ 2 ] = - 1.0/2 * p;
	coeffs[ 3 ] = 1;

	(void) SolveCubic(coeffs, s);

	/* ... and take the one real solution ... */

	z = s[ 0 ];

	/* ... to build two quadric equations */

	u = z * z - r;
	v = 2 * z - p;

	if (IsZero(u))
	    u = 0;
	else if (u > 0)
	    u = sqrt(u);
	else
	    return 0;

	if (IsZero(v))
	    v = 0;
	else if (v > 0)
	    v = sqrt(v);
	else
	    return 0;

	coeffs[ 0 ] = z - u;
	coeffs[ 1 ] = q < 0 ? -v : v;
	coeffs[ 2 ] = 1;

	num = SolveQuadric(coeffs, s);

	coeffs[ 0 ]= z + u;
	coeffs[ 1 ] = q < 0 ? v : -v;
	coeffs[ 2 ] = 1;

	num += SolveQuadric(coeffs, s + num);
    }

    /* resubstitute */

    sub = 1.0/4 * A;

    for (i = 0; i < num; ++i)
	s[ i ] -= sub;

    return num;
}


	
////////////////////////////////////////////////////////////////////////////////
/// CObject class
class CObject
{
public:
	CObject();
	CObject(CSphere* sphere, int id);
	CObject(CPrism* prism, int id);
	CObject(CChecker* checker, int id);
	CObject(CCylinder* cylinder, int id);
	CObject(CTorus* torus, int id);
	
	// add more constructors CPyramid etc ...
       ~CObject();
public:
	 CSphere* m_Sphere;		// pointer to object CSphere class
	 CPrism*  m_Prism;
	 CChecker*  m_Checker;
	 CCylinder* m_Cylinder;
	 CTorus* m_Torus;
	 int m_ID;			 // object ID
	 double m_Light_absorbed;
	 double m_Ks;	 	// material type
	 double m_Kdr,m_Kdg,m_Kdb;
	 double m_Iar,m_Iag,m_Iab;		// Ambient light intensity constant
	 double m_Krg;		// Reflectivity
	 double m_Ktg;		// Refractivity (ie. denseness)
	 double m_R;
	 double m_G;
	 double m_B;
	 int   m_Phong;
	 float m_N;		// for transperancy factor
	 Vector3f m_Lightray;	 	// incoming light ray
};

CObject::CObject()
{
}

CObject::~CObject()
{
}

CObject::CObject(CSphere* sphere, int id)
{
	
	m_Sphere = sphere;
	m_ID = id;
}
CObject::CObject(CPrism* prism, int id)
{
	m_Prism = prism;
	m_ID = id;
}

CObject::CObject(CChecker* checker, int id)
{
	m_Checker = checker;
	m_ID = id;
}

CObject::CObject(CCylinder* cylinder, int id)
{
	m_Cylinder = cylinder;
	m_ID = id;
}

CObject::CObject(CTorus* torus, int id)
{
	m_Torus = torus;
	m_ID = id;
}
///////////////////////////////////////////////////////////////////////////////
// CObject CList class
class CList
{
public:
	CObject* m_Objects[MAX_OBJECTS];
	int m_NumObjects;
public:
	CList();
	~CList();
public:
	void Add(CObject* obj);
};

///////////////////////////////////////////////////////////////////////////////
// Implimentation of List
CList::CList()
{
	for(int i = 0; i < MAX_OBJECTS; i++)
		m_Objects[i] = new CObject();
	m_NumObjects = 0;
}
// Destructor
CList::~CList()
{	
	for(int i = 0; i < MAX_OBJECTS; i++)
		delete m_Objects[i];
	
}
////////////////////////////////////////////////////////////////////////////////
/// CList Add function
void CList::Add(CObject* obj)
{
	 m_Objects[m_NumObjects] = obj;
	 m_NumObjects++;
}
///////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
/// View class

class CView
{
public:
	// Constructor
	CView();
	// Destructor
	~CView();
		
public:
	Vector3f m_Eye_position;
	CList *m_List;
	
};
/////////////////////////////////////////////////////////////////////////
CView::CView()
{
	m_List = new CList();	
}

CView::~CView()
{
	
}

/*
Vector3f* Normalize(double x, double y, double z)
{
 Vector3f* vector;

//	cerr << "Normalizing ......\n";
	vector = new Vector3f;
	
	vector->x = x/(sqrt(pow(x,2) + pow(y,2) + pow(z,2)));
	vector->y = y/(sqrt(pow(x,2) + pow(y,2) + pow(z,2)));
	vector->z = z/(sqrt(pow(x,2) + pow(y,2) + pow(z,2)));

 return vector;
}

Vector3f* DirVector(Vector3f* v1, Vector3f* v2)
{
 Vector3f* NDirV;
 Vector3f* DirV;
 char in;	// for testing

 	NDirV = new Vector3f;
 	DirV = new Vector3f;
 	

 DirV->x = v1->x - v2->x;
 DirV->y = v1->y - v2->y;
 DirV->z = v1->z - v2->z;
 NDirV = Normalize(DirV->x, DirV->y, DirV->z);

 return NDirV;
 }

*/





