// pch.h: 미리 컴파일된 헤더 파일입니다.
// 아래 나열된 파일은 한 번만 컴파일되었으며, 향후 빌드에 대한 빌드 성능을 향상합니다.
// 코드 컴파일 및 여러 코드 검색 기능을 포함하여 IntelliSense 성능에도 영향을 미칩니다.
// 그러나 여기에 나열된 파일은 빌드 간 업데이트되는 경우 모두 다시 컴파일됩니다.
// 여기에 자주 업데이트할 파일을 추가하지 마세요. 그러면 성능이 저하됩니다.
#define _CRT_SECURE_NO_WARNINGS

#ifndef PCH_H
#define PCH_H

// 여기에 미리 컴파일하려는 헤더 추가
#include "framework.h"

#pragma comment(lib, "winmm.lib")

#ifdef _WIN64
#define WIN64
#endif

#ifdef WIN64
#ifdef _DEBUG
#pragma comment(lib, "opencv_world440d.lib")
#else
#pragma comment(lib, "opencv_world440.lib")
#endif

#include <opencv2/opencv.hpp> // for video
#include <opencv2/core/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/videoio.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>

#else
#pragma comment(lib, "OpenCV2.4_x32\\lib\\opencv_imgproc242_x32.lib")
#pragma comment(lib, "OpenCV2.4_x32\\lib\\opencv_highgui242_x32.lib")
#pragma comment(lib, "OpenCV2.4_x32\\lib\\opencv_core242_x32.lib")
#pragma comment(lib, "OpenCV2.4_x32\\lib\\opencv_features2d242_x32.lib")
#pragma comment(lib, "OpenCV2.4_x32\\lib\\opencv_contrib242_x32.lib")
//CV_NO_BACKWARD_COMPATIBILITY
#include "OpenCV2.4_x32\\include\\opencv\\cv.h"
#include "OpenCV2.4_x32\\include\\opencv\\highgui.h"
#include "OpenCV2.4_x32\\include\\opencv\\cxcore.h"
#endif

#include "afxdialogex.h"
#include <iostream>
#include <stdio.h>
#include <string>
#include <vector>
#include <map>
#include <cmath>
#include <atlimage.h>
#include <functional>
#include <cstring>  // memcpy
#include <cstdlib>  // malloc/free


using namespace std;


#include "Utils.h"

#define CHECKTIME_KHB


#endif //PCH_H
