#pragma once

typedef enum
{
	GZ_CAMERA_BOTTOM,
	GZ_CAMERA_TOP,
	GZ_CAMERA_MAX
} eGzCamera;


enum eFUNCTYPE
{
	FUNCTYPE_NONE,
	ARITH_ADD,
	ARITH_SUBTRACT,
	ARITH_DIFFERENCE,
	ARITH_MULTIPLY,
	ARITH_DIVIDE,


};

struct GRAYPOS
{
	cv::Point3f SphereVec;
	int GrayLev;
};

struct iCompMat3x3
{
	int comp11;
	int comp12;
	int comp13;
	int comp21;
	int comp22;
	int comp23;
	int comp31;
	int comp32;
	int comp33;
};

struct fCompMat3x3
{
	float comp11;
	float comp12;
	float comp13;
	float comp21;
	float comp22;
	float comp23;
	float comp31;
	float comp32;
	float comp33;
};
//typedef unsigned(__cdecl* PFNNOTIFYCALLBACK) (eFuncNotifier nofi, UINT32 param1, UINT64 param2, UINT64 param3, void* userData);

#define _SAVE_DEBUG_IMAGE


/******************** Common ********************/
#define _max(a,b)            (((a) > (b)) ? (a) : (b))
#define _min(a,b)            (((a) < (b)) ? (a) : (b))

#define _RED Scalar(0, 0, 255)
#define _GREEN Scalar(0, 255, 0)
#define _BLUE Scalar(255, 0, 0)
#define _MAGENTA Scalar(255, 0, 255)
#define _WHITE Scalar(255, 255, 255)
		
#define _LGRAY Scalar(150, 150, 150)
#define _GBLACK Scalar(50, 50, 50)
#define _RPINK Scalar(128, 64, 255)
#define _ORANGE Scalar(64, 128, 255)
#define _GOLD Scalar(64, 200, 255)
#define _EMERALD Scalar(255, 200, 64)
#define _GBLUE Scalar(216, 184, 32)

/******************** Common ********************/

#define MAXSTRSIZE 256
#define HALF 0.5

#define GZ_CAMPARAM_TIMERESOLUTION (1.0E-6) //Time Stamp Resolution
#define GRAVITY_FORCE 9.81 //중력가속도

#define PIE 3.14159265358979323846
#define RAD2DEG 57.2957795129
#define DEG2RAD 0.01745329252

#define	BALL_SIZE		(4.27) //cm
#define	BALL_HALF		(2.135)//cm

#define MAXBALLRADIUS 120
#define MINBALLRADIUS 35
#define TRAJ_IMAGE_WIDTH		2048
#define TRAJ_IMAGE_HEIGHT		660
#define READY_IMAGE_WIDTH		2048
#define READY_IMAGE_HEIGHT		1088
#define	RESOLUTION_X	2048 //#define FULLIMAGESIZEHOR 2048
#define RESOLUTION_Y	1088 //#define FULLIMAGESIZEVER 1088

#define PREVIEW_BUFFER_SIZE			90
#define SHOT_BUFFER_SIZE			20		// Ready image(1) + Trajectory(10) 

#define COLOR_MAX 255
#define COLOR_MID 128
#define COLOR_MIN 0