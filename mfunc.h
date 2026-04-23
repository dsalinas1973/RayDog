// func.h holds main function definitions
#define SPHERE_ID 1
#define PRISM_ID 2
#define CHECKER_ID 3
#define CYLINDER_ID 4
#define TORUS_ID 5
#define MAX_DEPTH 2
#define LIGHTFACTOR 50
#include <math.h>

int depth = 0;

typedef struct{
		double x;
		double y;
		double z;
}Vector3f;

typedef struct{
		int u;
		int v;
}Vector2i;

typedef struct pixel_tag
{
	short R;
	short G;
	short B;
}Pixel;



	
Pixel PixMap[100][100];

int ParseData(char*);
void get_comments();
void get_frustrum();
void get_background();
void get_lightsource();
void get_checker();
void get_cylinder();
void get_sphere();
void get_prism();
void get_torus();
void OutputView();
void OutputFile(Pixel pixel);
double dot(Vector3f* A, Vector3f* B);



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
