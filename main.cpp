// main file.cpp
#include <iostream.h>
#include <fstream.h>
#include <math.h>
#include "mfunc.h"
#include "Objects.h"
#include "Vector.h"

// GLOBALS

ifstream Input_file;
ofstream OutFile;
int ObjNum;
CView* pView;
CLight* pLight;


CIntense* GetShortestRay(CIntense* root, int Num);

Vector3f *Cross(Vector3f* A, Vector3f* B);

Pixel TraceRay(int depth, Vector3f* V1, Vector3f* V2, CObject* OriginObj);


Vector3f* Normalize(double x, double y, double z);

void get_surface(CObject* pObj);

CIntense* Intensity(Vector3f* N, Vector3f* Point, CObject* pObj);

int Shadow(Vector3f* L, Vector3f* Point, CObject* pObj);


main(int argc, char* argv[])
{
	int result = 1;
	ObjNum = 0;
	pView = new CView();
	pLight = new CLight();
	Pixel pix;
	// raydog commmand line RAYDOG <input file> <output file>
	/*if(argc != 3)
		cerr << "The command line is RAYDOG <input file> <output file> ";
	else
	{*/
		// open file and parse data
		result = ParseData("ray.dat");
		if(!result)
			cerr << "Problem parsing file ... check input file ";
	//}

	// call ray trace recursive function
	OutputView();
	
	return 0;
}


int ParseData(char* file_name)
{
	
	char index;
	
	// open file (argv 1)
	Input_file.open(file_name, ios::in | ios::nocreate);
	// can't open file display err message
	if(Input_file.fail())
	{
			cerr << "Could not open file ... " << file_name << "\n";
			return 0;
	}
	else
	{
		// read in file and start parsing data
		while(!Input_file.eof())
		{
			Input_file >> index;
			if  (!Input_file.eof())
			{
			// need to skip to next line
				switch(index)
				{
				case '#':
					get_comments( );			// commments
					break;
				case 'v':	
					get_frustrum( );			// perspective frustrum
					break;
				case 'b':	
					get_background( );		// background colour
					break;
				case 'l':	
					get_lightsource( );		// point light sources
					break;
				case 'c':	
					get_cylinder( );			// cylinder coordinates
					break;
				case 's':	
					get_sphere();			// sphere coordinates
					break;
				case 'p':
					get_prism( );			// pyramid coordinates
					break;
				case 't':
					get_torus( );			// torus coordiantes
					break; 				
				case 'g':
					get_checker( );
					break;
				default:
					break;
				};
		 	}
		}
		return 1;
	}
}


void get_comments( )
{
	char c;
	
	cout << "getting comments\n";
	//while( Input_file.get(c)  != '\n');
		
}

void get_frustrum( )
{	
		char shit;
	double x,y,z;
	
	cout << "getting frustrum\n";
	// get the eye position
	Input_file >> x >> y >> z;
	cout << "I just read " << x << y << z << '\n';
	// vector is now normalized
	pView->m_Eye_position.x = x;
	pView->m_Eye_position.y = y;
	pView->m_Eye_position.z = z; 	

}	

void get_background( )
{	
	cout << "getting background\n";
}

void get_lightsource( )
{	
	int i;
	cout << "getting lightsource\n";
	// from input file l i x y z where i is the # of light source
	Input_file >> i >> pLight->m_Pixel[i].x >> pLight->m_Pixel[i].y >> pLight->m_Pixel[i].z >> pLight->m_Light[i].x >> pLight->m_Light[i].y >>pLight->m_Light[i].z>>pLight->m_Ii[i];
	// set the number of light sources
	pLight->m_Num++;
}

void get_surface(CObject* pObj)
{
	cout << "getting surface\n";
	Input_file >> pObj->m_R >> pObj->m_G >> pObj->m_B;
	Input_file >> pObj->m_Iar >> pObj->m_Iag >> pObj->m_Iab ;
	Input_file >> pObj->m_Kdr >> pObj->m_Kdg >> pObj->m_Kdb >> pObj->m_Ks >> pObj->m_Phong;
	Input_file >> pObj->m_Krg;		// Reflectivity value.
	Input_file >> pObj->m_N;		// refract index
	Input_file >> pObj->m_Ktg;		// Refractivity value
	cerr << pObj->m_N;
	
}

void get_cylinder( )
{	
	int x_rad,z_rad,length,ymin,ymax;
	CCylinder* pCylinder = new CCylinder();
	CObject* pObj;
	Vector3f center;
	
	cout << "getting cylinder\n";
	Input_file >> center.x >> center.y >> center.z >> x_rad >> z_rad >> ymin >> ymax;
	pCylinder->m_Center.x = center.x;
	pCylinder->m_Center.y = center.y;
	pCylinder->m_Center.z = center.z;
	pCylinder->X_Rad = x_rad;
	pCylinder->Z_Rad = z_rad;
	pCylinder->YMin = ymin;
	pCylinder->YMax = ymax;
	
	pObj = new CObject(pCylinder,CYLINDER_ID);
	
	get_surface(pObj);
	
	pView->m_List->Add(pObj);
}

void get_sphere()
{
	int x,y,z,r;
	CSphere* pSphere;
	CObject* pObj;
	
	pSphere = new CSphere();
	
	cout << "getting sphere\n";
	// get the center (x,y,z) position & radius of the sphere
	Input_file >> x >> y >> z >> r;
	pSphere->m_Center.x = (double)x;
	pSphere->m_Center.y = (double)y;
	pSphere->m_Center.z = (double)z;
	pSphere->m_Radius = r;
	pSphere->m_Radius_Sqr = (int)pow(pSphere->m_Radius , 2);
	
	// add CSphere to the CList of CObjects
	pObj = new CObject(pSphere, SPHERE_ID);
	
	// call to get surface properties of object
	get_surface(pObj);

	pView->m_List->Add(pObj);
	
	// increment object number
	
	
}


void get_checker()
{
	CChecker* pChecker;
	CObject* pObj;
	
	cerr << "getting the checkerboard.\n";
	pChecker = new CChecker();
	
	pObj = new CObject(pChecker,CHECKER_ID);
	
	pObj->m_R = pObj->m_G = pObj->m_B = 255;
	pObj->m_Ks = 0.8;
	pObj->m_Phong = 8;
	pObj->m_Krg = 0.0;
	
	pView->m_List->Add(pObj);
}


void get_torus( )
{
	int x,y,z,r;
	CTorus* pTorus;
	CObject* pObj;
	double r1,r2,r3;
	
	
	pTorus = new CTorus();
	
	cout << "getting torus\n";
	// get the center (x,y,z) position & radius of the sphere
	Input_file >> x >> y >> z >> r1 >> r2 >> r3;
	pTorus->m_Center.x = (double)x;
	pTorus->m_Center.y = (double)y;
	pTorus->m_Center.z = (double)z;
	pTorus->m_MajRadius = r1;
	pTorus->m_MinRadius = r2;
	pTorus->m_NormRadius = r3;
	
	// set the radius of the bounding sphere
	pTorus->BoundSphere->m_Radius = (int) (r1 + max(r2,r3));		// set radius
	pTorus->BoundSphere->m_Radius_Sqr = (int) pow((r1 + max(r2,r3)),2);	// square of radius
	pTorus->BoundSphere->m_Center.x = (double)x;
	pTorus->BoundSphere->m_Center.y = (double)y;
	pTorus->BoundSphere->m_Center.z = (double)z;
	
	// add CSphere to the CList of CObjects
	pObj = new CObject(pTorus, TORUS_ID);
	
	// call to get surface properties of object
	get_surface(pObj);

	pView->m_List->Add(pObj);
	
	// increment object number
}


void get_prism( )
{	
	int x1,x2,x3,y1,y2,y3,z1,z2,z3;
	CPrism* pPrism;
	CObject* pObj;
	
	pPrism = new CPrism();
	cout << "getting prism\n";
	
	Input_file >> x1 >> y1 >> z1 >> x2 >> y2 >> z2 >> x3 >> y3 >> z3;
	
	pPrism->GetCoefficients(x1,y1,z1,x2,y2,z2,x3,y3,z3);
	pPrism->m_Max.x = max(x1,max(x2,x3));
	pPrism->m_Max.y = max(y1,max(y2,y3));
	pPrism->m_Max.z = max(z1,max(z2,z3));
	pPrism->m_Min.x = min(x1,min(x2,x3));
	pPrism->m_Min.y = min(y1,min(y2,y3));
	pPrism->m_Min.z = min(z1,min(z2,z3));
	pPrism->m_Points[0].x = x1;
	pPrism->m_Points[0].y = y1;
	pPrism->m_Points[0].z = z1;
	pPrism->m_Points[1].x = x2;
	pPrism->m_Points[1].y = y2;
	pPrism->m_Points[1].z = z2;
	pPrism->m_Points[2].x = x3;
	pPrism->m_Points[2].y = y3;
	pPrism->m_Points[2].z = z3;

	//cerr << "In get-Prism() m_Max.x = "<<pPrism->m_Max.x<<'\n';
	pObj = new CObject(pPrism, PRISM_ID);

	get_surface(pObj);

	pView->m_List->Add(pObj);
}


Pixel TraceRay(int depth, Vector3f* RayOrigin, Vector3f* RayDir, CObject* OriginObj)
{
CObject* pObj;
CObject* HitObject = NULL;
CIntense* intense = NULL;
CIntense* tempI = NULL;
Pixel local, reflect, refract;
int Intersected,Stupid;
char shit;
double MinLength = 20000;
int NumofHits = 0;

Intersected = Stupid = 0;	// will set recursive if 1     MAXDEPTH

	//intense = new CIntense();
 if(depth < MAX_DEPTH )
 {
	// determine if ray intersects objects 	
 	pObj = new CObject();
	
	for(int i = 0; i < pView->m_List->m_NumObjects; i++)
	{
		pObj = pView->m_List->m_Objects[i];
		// find object type
 		switch(pObj->m_ID)
 		{
 			case 1:
 			 	if(pObj->m_Sphere->Find_intersection(RayOrigin, RayDir))
 			 	{ 		
 			 		tempI = Intensity(pObj->m_Sphere->N_Point,pObj->m_Sphere->I_Point, pObj);
 			 		tempI->RayLength = pObj->m_Sphere->m_RayLength;
 			 		
 			 		if (tempI->RayLength < MinLength)
 			 		{
 			 			intense = tempI;		 			 		
 			 			MinLength = tempI->RayLength;
 			 			HitObject = pObj;
 			 		}
 			 		tempI = NULL;
 			 		NumofHits++;			 				
	  			 	Intersected = 1;
  			 	}
  			 	 break;
  			  case 2:
 			 	if (pObj->m_Prism->Find_intersection(RayOrigin,RayDir) == 1)
 			 	{
 			 		tempI = Intensity(&pObj->m_Prism->P_n,&pObj->m_Prism->I_Point,pObj);
 			 		tempI->RayLength = pObj->m_Prism->m_RayLength; 			 			
 			 		if (tempI->RayLength < MinLength)
 			 		{
 			 			intense = tempI;
 			 			MinLength = tempI->RayLength;
 			 			HitObject = pObj;
 			 		}
 			 		Intersected = 1;
 			 	}
 			 	break;
 			 case 3:
 			 {
 			 	
 			 	if (pObj->m_Checker->Find_intersection(RayOrigin,RayDir) == 1)
 			 	{ 				
 			 	  	int tempi = (int)abs(pObj->m_Checker->I_Point.x);
				  	int temp = (int)abs(pObj->m_Checker->I_Point.z);
			
					if (((pObj->m_Checker->I_Point.x < 1000) && (pObj->m_Checker->I_Point.z <1000)) && ((pObj->m_Checker->I_Point.x > -1000) && (pObj->m_Checker->I_Point.z >-1000)))
					{
						if ((tempi % 50) > 25)
							if ((temp % 50) > 25)
							{
								pObj->m_Iar = 0.4;
								pObj->m_Iag = pObj->m_Iab = 0.4;
								pObj->m_Kdr = 0.3;
								pObj->m_Kdg = pObj->m_Kdb = 0.3;
							}
							else
							{
								pObj->m_Iar = pObj->m_Iag = pObj->m_Iab = 0.01;
								pObj->m_Kdr = pObj->m_Kdg = pObj->m_Kdb = 0.01;
							}
						else
							if ((temp % 50) > 25)
							{
								pObj->m_Iar = pObj->m_Iag = pObj->m_Iab = 0.01;
								pObj->m_Kdr = pObj->m_Kdg = pObj->m_Kdb = 0.01;
							}
							else
							{	
								pObj->m_Iar =  0.4;
								pObj->m_Iab = pObj->m_Iag = 0.4;
								pObj->m_Kdr = 0.3;
								pObj->m_Kdg = pObj->m_Kdb = 0.3;
							}
					}		
 			 		tempI = Intensity(&pObj->m_Checker->N_Point,&pObj->m_Checker->I_Point,pObj);
 			 		tempI->RayLength = 1000; //pObj->m_Checker->m_RayLength;
 			 		if (tempI->RayLength < MinLength)
 			 		{
 			 			intense = tempI;
 			 			MinLength = tempI->RayLength;
 			 			HitObject = pObj;
 			 		}
 			 		NumofHits++;
 			 		Intersected = 1;
 			 	}
 			 	break;
 			 }
 			 case 4:
 			 {
 			 	if (pObj->m_Cylinder->Find_intersection(RayOrigin,RayDir) == 1)
 			 	{
 			 		tempI = Intensity(&pObj->m_Cylinder->N_Point,&pObj->m_Cylinder->I_Point,pObj);
 			 		tempI->RayLength = pObj->m_Cylinder->m_RayLength;
 			 		if (tempI->RayLength < MinLength)
 			 		{
 			 			intense = tempI;
 			 			MinLength = tempI->RayLength;
 			 			HitObject = pObj;
 			 		}
					Intersected = 1;
 			 	}
 			 	break;
 			 }
 			 case 5:
 			 	if (pObj->m_Torus->BoundSphere->Find_intersection(RayOrigin,RayDir) == 1)
 			 	{
 			 	 if (pObj->m_Torus->Find_intersection(RayOrigin,RayDir) == 1)
 			 	 {
 			 		tempI = Intensity(pObj->m_Torus->N_Point,pObj->m_Torus->I_Point,pObj); 			 		
 			 		tempI->RayLength = pObj->m_Torus->m_RayLength;
 			 		if (tempI->RayLength < MinLength)
 			 		{
 			 			intense = tempI;
 			 			MinLength = tempI->RayLength;
 			 			HitObject = pObj;
 			 		}
					Intersected = 1;
 				 }
 				}
 				break;
 			default:
 				 break;
 				
 		};
 	}
 	
 	// trace reflected ray
 	if(Intersected == 1)
 	{
 		Vector3f tempV;
 		depth++;
 		if(HitObject->m_Krg != 0.0)
 			reflect = TraceRay(depth,intense->Origin, intense->ReflectRay,OriginObj);
 		
 		//refract = TraceRay(depth,intense->Origin, intense->RefractRay,OriginObj);
 		//refract.R = refract.B = refract.G = 0;
 		
 		tempV.x = reflect.R/255;
 		tempV.y = reflect.G/255;
 		tempV.z = reflect.B/255;
 		
 		if (depth != MAX_DEPTH) //&& (HitObject->m_Krg != 0.0))
		{			 		
			//local.R = (short)((intense->pixel->x) * (255 + (HitObject->m_Krg * reflect.R + HitObject->m_Ktg * refract.R)));
		 	//local.G = (short)((intense->pixel->y) * (255 + (HitObject->m_Krg * refract.G + HitObject->m_Ktg * refract.R)));
 			//local.B = (short)((intense->pixel->z) * (255 + (HitObject->m_Krg * refract.B + HitObject->m_Ktg * refract.R)));
 			
 			
 			//cerr << "Reflection factor = " << HitObject->m_Krg<<'\n';
 			//cerr <<"tempV = "<<tempV.x<<' '<<tempV.y<<' '<<tempV.z<<'\n';
 			local.R = (short)(255*(intense->pixel->x) + (HitObject->m_Krg * reflect.R));
		 	local.G = (short)(255*(intense->pixel->y) + (HitObject->m_Krg * reflect.G));
 			local.B = (short)(255*(intense->pixel->z) + (HitObject->m_Krg * reflect.B));
 			
 			//local.R = reflect.R;
 			//local.G = reflect.G;
 			//local.B = reflect.B;
 		}
 		else
 		{ 			
 			local.R = (short)(intense->pixel->x * 255);
 			local.G = (short)(intense->pixel->y * 255);
 			local.B = (short)(intense->pixel->z * 255);
 		}
 	}
 	else
 	{	 		
 		local.R = 0;
 		local.G = 0;
 		local.B = 0;	
 	}
 	
 	if (local.R > 255)
 		local.R = 255;
 	if (local.G > 255)
 		local.G = 255;
 	if (local.B > 255)
 		local.B = 255;
 	if (local.R < 0)
 		local.R = 0;
 	if (local.G < 0)
 		local.G = 0;
 	if (local.B < 0)
 		local.B = 0;
 		
 	
 }	
 return local;
}


///////////////////////////////////////////////////////////////////////////////
//p 50 50 50 100 50 50 75 100 60
//255 0 0 90 0.4 0.28 7
//s 100 75 100 40
void OutputView()
{
	
	Vector3f* RayDir  ;
	Vector3f* RayOrigin = new Vector3f;
	Vector3f tempV;
	Pixel pixel;
	int MaxColor = 255;
	int Height;
	int Width= Height = 600;
	char shit;
	CObject* pObj = new CObject();
	
	OutFile.open("Image.ppm");
	OutFile << "P3\n" << "# Image.ppm\n" << Width << ' ' << Height << '\n';
	OutFile << MaxColor << '\n';
	
	int X = (int)(Width/2 + pView->m_Eye_position.x);
	int Y = (int)(Height/2 + pView->m_Eye_position.y);

	cerr << "Number of Objects read is "<<pView->m_List->m_NumObjects<<'\n';
	for (int y = 300; y > -300; y--)
	{
		for (int x = -300; x < 300; x++)
		{
			tempV.x = x;
			tempV.y = y;
			tempV.z = -150;
			 			
			RayDir = DirVector(&tempV,&pView->m_Eye_position);			
			
			RayOrigin->x = pView->m_Eye_position.x;
			RayOrigin->y = pView->m_Eye_position.y;
			RayOrigin->z = pView->m_Eye_position.z;
			//RayOrigin = Normalize(RayOrigin->x,RayOrigin->y,RayOrigin->z);
			
			pixel = TraceRay(0,RayOrigin,RayDir,pObj);
			
			OutputFile(pixel);
		}
	}
		
}

void OutputFile(Pixel colors)
{
	
	//cerr << colors.R << ' ' << colors.G << ' ' << colors.B << '\n';
	OutFile << colors.R << ' ' << colors.G << ' ' << colors.B << ' ';
	
}
///////////////////////////////////////////////////////////////////////////////








CIntense* Intensity(Vector3f* N, Vector3f* Point, CObject* pObj)
{
 Pixel pixel;
 CIntense* intense = new CIntense();	// holds the Intensity structure
 Vector3f* L = new Vector3f;	// LIGHT VECTOR
 Vector3f* R = new Vector3f;	// REFLECTION VECTOR
 Vector3f* V = new Vector3f;    // VIEW VECTOR
 Vector3f* H = new Vector3f;	// HALF VECTOR
 Vector3f* D = new Vector3f;	// DIRECTION VECTOR
 Vector3f* temp = new Vector3f;
 double intensity = 0.0f;
 int Ir,Ig,Ib;
 double I_amb = 0.0f;
 double SLightR, SLightG, SLightB;
 double I_diff_R,I_diff_G,I_diff_B, I_spec, num, diff,Ii;
 double n; // refraction index calculation
 double ambient_term_R,ambient_term_G,ambient_term_B;
 double diffuse_term_R,diffuse_term_G,diffuse_term_B;
 double specular_term;
 double tempR,tempG,tempB,totalR,totalG,totalB;
 double lenD, lenN, raycos1, raycos2;	// used for refraction

 char shit;
    	
 	ambient_term_R = pObj->m_Iar;
 	ambient_term_G = pObj->m_Iag;
 	ambient_term_B = pObj->m_Iab;
 	
 	intense->Origin = Point;		//<-------------
 	
 	// calculate the direction vector
 	D = DirVector(&pView->m_Eye_position, Point);
 	
 	//cout << "AMBIENT " << I_amb << "\n";
	for(int i = 0; i < pLight->m_Num; i++)
	{
		L = DirVector(&pLight->m_Light[i], Point);
		Ii = pLight->m_Ii[i];
		
		//if light vector intersects an object set to ambient light
		
		N = Normalize(N->x, N->y, N->z);
		diff = dot(N,L);
		
		temp->x = ((2*diff)*(N->x)) - L->x;
		temp->y = ((2*diff)*(N->y)) - L->y;
		temp->z = ((2*diff)*(N->z)) - L->z;
		R = Normalize(temp->x,temp->y,temp->z);
		
		int result = Shadow(L, Point,pObj);
		if (result == 0)
		{		
			if((diff < 0) || (diff > 90))
			{
				//cerr << "Bad Angle !!!!\n";
				diffuse_term_R = diffuse_term_G = diffuse_term_B = 0.0f;
				specular_term = 0.0f;								
			}
			else
			{
		 		diffuse_term_R = Ii * diff * (pObj->m_Kdr);
		 		diffuse_term_G = Ii * diff * (pObj->m_Kdg);
		 		diffuse_term_B = Ii * diff * (pObj->m_Kdb);		 				
				
				V = Normalize(pView->m_Eye_position.x, pView->m_Eye_position.y, pView->m_Eye_position.z);											
				
				H->x = (L->x + V->x) / 2;
				H->y = (L->x + V->y) / 2;
				H->z = (L->x + V->z) / 2;
				num = dot(V, R);
				if(num < 0)
					specular_term = 0.0f;
				else
					specular_term = Ii * pObj->m_Ks * (pow(num, pObj->m_Phong));
			}
			tempR = (double)(ambient_term_R + (diffuse_term_R * pLight->m_Pixel[i].x) + specular_term);
			tempG = (double)(ambient_term_G + (diffuse_term_G * pLight->m_Pixel[i].y) + specular_term);
			tempB = (double)(ambient_term_B + (diffuse_term_B * pLight->m_Pixel[i].z) + specular_term);
		}
		else
		{
			tempR = (double)(ambient_term_R);
			tempG = (double)(ambient_term_G);
			tempB = (double)(ambient_term_B);
		}
			
		Vector3f* tempV = new Vector3f;
		float tempf = dot(D,N);
		
		intense->ReflectRay->x = -D->x + 2*(tempf)*N->x;
		intense->ReflectRay->y = -D->y + 2*(tempf)*N->y;
		intense->ReflectRay->z = -D->z + 2*(tempf)*N->z; 		
		
		
		//  refracted determined by m_N != 1 if n_N = 1 opaque
		// new refraction stuff
		// T = 1/n I - (cos@2 - 1/n cos@1)N
		// n = n1/n2 where n2 = 1
		// cos@2 = n(1 - 1/n^2(1 - cos^2@1))^1/2
					
		// calculate n
		
		if(pObj->m_N != 1.0)
		{
			n = pObj->m_N;
			// find the incident angle Dir and Normal
			lenD = sqrt((D->x * D->x) + (D->y * D->y) + (D->z * D->z));
			lenN = sqrt((N->x * N->x) + (N->y * N->y) + (N->z * N->z));
		
			raycos1 = dot(D,N)/(lenD * lenN);
			raycos2 = n * pow((1 - (1/(n*n))*(1 - (raycos1 * raycos1))),0.5);
			// calculate T
			intense->RefractRay->x = (((1/n) * D->x)  - (raycos2 - ((1/n) * raycos1))*N->x);
			intense->RefractRay->y = (((1/n) * D->y)  - (raycos2 - ((1/n) * raycos1))*N->y);		
			intense->RefractRay->z = (((1/n) * D->z)  - (raycos2 - ((1/n) * raycos1))*N->z);		
			//cerr << "Refract " << intense->RefractRay->x << " " << intense->RefractRay->y
			//<< " " << intense->RefractRay->z << "\n";
					
		}	 		
		//if ((intense->pixel->x < tempR) || (intense->pixel->y < tempG) || (intense->pixel->z < tempB))
		//{
			intense->pixel->x += tempR;  	// Ia is ambient lightt
			intense->pixel->y += tempG;
			intense->pixel->z += tempB;
		//}
	}
	return intense;
}


int Shadow(Vector3f* RayDir, Vector3f* RayOrigin, CObject* OriginObj )
{
	CObject* pObj;
	int Hit = 0;   //pessimistic

	for(int i = 0; i < pView->m_List->m_NumObjects; i++)
	{
		pObj = pView->m_List->m_Objects[i];
		//cerr << "pObj->m_ID in Shadow is "<<pObj->m_ID<<'\n';
		if(pObj != OriginObj)		
		{
	 		switch(pObj->m_ID)
 			{
 			case 1:
 			 	if (pObj->m_Sphere->Find_intersection(RayOrigin, RayDir))
 			 		if (pObj->m_Sphere->I_Point->x != RayOrigin->x)
 			 			Hit = 1;
 			 	break;
 			case 2:
 			 	if (pObj->m_Prism->Find_intersection(RayOrigin,RayDir))
 			 		Hit = 1;
 			 	break;
 			case 3: 			
 			 	if (pObj->m_Checker->Find_intersection(RayOrigin,RayDir))
 			 		Hit = 1;
 			 	break; 			
 			case 5 :
 				//cerr << "Finding intersection of Torus " << "\n";
 				if (pObj->m_Torus->Find_intersection(RayOrigin,RayDir))
 			 		Hit = 1;
 			 	break; 	
 			default:
 			 	break;
 		};
 	     }
	}
	return Hit;
}





Vector3f *Cross(Vector3f* A, Vector3f* B)
{
Vector3f* result;

result->x = A->y*B->z - B->y*A->z;
result->y = A->x*B->z - B->x*A->z;
result->z = A->x*B->y - B->x*A->y;

return result;
}


double dot(Vector3f* A, Vector3f* B)
{
	return ((A->x * B->x) + (A->y * B->y)  + (A->z * B->z));
}

