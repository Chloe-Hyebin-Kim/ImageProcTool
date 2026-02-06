
#include "pch.h"
#include "MMSystem.h" //timeGetTime
#include "Utils.h"
#include "ChloeDefine.h"
#include "ImageCore.h"

bool EndsWithNoCase(const CString& s, const CString& suffix)
{
	return s.GetLength() >= suffix.GetLength() &&
		s.Right(suffix.GetLength()).CompareNoCase(suffix) == 0;
}

CString RemoveFileExtension(const CString& fileName)
{
	int dot = fileName.ReverseFind(_T('.'));
	return (dot > 0) ? fileName.Left(dot) : fileName; // 확장자 없음 대비
}

CString GetFileNameFromPath(const CString& fullPath)
{
	CString fileExtension = fullPath.Right(4);
	if ((fileExtension == ".png") || (fileExtension == ".jpg") ||
		(fileExtension == ".bmp") || (fileExtension == "jpeg"))
	{
		int pos = fullPath.ReverseFind(_T('\\'));
		CString filename = (pos >= 0) ? fullPath.Mid(pos + 1) : fullPath;

		//CString filename = fullPath.Right(fullPath.GetLength() - fullPath.ReverseFind('\\') - 1);
		return filename;
	}
	else
	{
		return fullPath;
	}
}

CString GetFileMidPath(const CString& fullPath, const CString& rootPath)
{
	CString filename = GetFileNameFromPath(fullPath);
	CString filePathNoName = fullPath.Left(fullPath.GetLength() - filename.GetLength());
	
	int pos = 0;
	
	while((filePathNoName.Mid(pos)).Compare(rootPath.Mid(pos)))
	{
		++pos;
	}
	
	CString fileMidPath = (pos > 0) ? filePathNoName.Mid(rootPath.GetLength(),pos) : filePathNoName;
	CString trimFileMidPath = fileMidPath.Mid(fileMidPath.Find(_T('\\')) + 1, fileMidPath.ReverseFind(_T('\\'))-1);

	return trimFileMidPath;
}

CString GetFullPathWithRoot(const CString& fullPath, const CString& rootPath/*, const CString& fileName*/)
{
	int pos = 0;
	while ((fullPath.Mid(pos)).Compare(rootPath.Mid(pos))) //fullPath 에 rootPath있는지 검사 
	{
		++pos;

		if(pos>5)//이정도만 해도 됨...!
			break;
	}
	CString fullPathWithRoot = (pos == 0) ? rootPath + fullPath : fullPath;
	
	return fullPathWithRoot;
}

char* GetCStringToCharArr(const CString& strTmp)
{
	char cTmp[1024];
	strncpy_s(cTmp, MAXSTRSIZE, CT2A(strTmp), _TRUNCATE);
	//WideCharToMultiByte(CP_UTF8, 0,strTmp.GetString(), -1,cTmp, MAXSTRSIZE,NULL, NULL);
	//sprintf(cTmp, "%s",strTmp);

	return cTmp;
}

cv::String  GetCStringToCvStr(const CString& strTmp)
{
	CT2A utf8Str(strTmp, CP_UTF8);
	cv::String cvStr = cv::String(utf8Str);
	return cvStr;
}


CString ConvertPathToSlash(const CString& strPath)
{
	CString result = strPath;
	result.Replace(_T("\\"), _T("/"));

	//CT2A utf8Str(result, CP_UTF8);
	//cv::String cvStr = cv::String(utf8Str);

	//char cResult[1024];
	//strncpy_s(cResult, MAXSTRSIZE, CT2A(result), _TRUNCATE);

	return result;
}


void GetTestImage(cv::Mat* pImageSet[])
{
	

#if 0
FILE* fp = nullptr;
	errno_t err = fopen_s(&fp, "TestPathIMG.csv", "r");//FILE* fp = fopen("testPath.csv", "r");
	if (err == 0 && fp)
	{
		//cv::Rect roi;
		int xMin = MAXINT;
		int xMax = 0;

		char cPath[MAXSTRSIZE]; //(%511[^,\r\n], (unsigned)_countof(cPath) ) : 511 = MAXSTRSIZE-1 (\0 NULL 고려)
		for (int i = 0; i < 4; i++)
		{
			/********** Bottom :ORIGIN_IDX **********/
			//int nread = fscanf_s(fp, "%f,%f,%f,%f,%511[^,\r\n]", &(arrBot[i].center_x), &(arrBot[i].center_y), &(arrBot[i].radius), &(arrBot[i].timestamp), cPath, (unsigned)_countof(cPath));//ballCenterPos, ballRadius , timestamp, 
			int nread = fscanf_s(fp, "%511[^,\r\n]",cPath, (unsigned)_countof(cPath));
			cv::Mat testImage = cv::imread(cPath, CV_8U);
			UtilsShowImg("testImage", testImage);
		}
	}

	fclose(fp);
#endif

	
	//char* cPath = GetCStringToCharArr(_T("D:/git/ImageProcTool2/TestImagePath/master_05-1.png"));	
	//cv::Mat img = cv::imread(cv::String(cPath), CV_8U);
	//cv::imshow("region_Tar", img);

	cv::String cvStr = GetCStringToCvStr(_T("D:/git/ImageProcTool2/TestImagePath/master_05-1.png"));
	cv::Mat img = cv::imread(cvStr, CV_8U);
	UtilsShowImg("region_Tar", img);

}

#ifdef UNICODE
bool IsFileExist(char* path)
{
	TCHAR tpath[MAX_PATH];
	MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED, path, -1, (LPWSTR)tpath, MAX_PATH);

	DWORD attr = GetFileAttributes(tpath);
	return (attr != INVALID_FILE_ATTRIBUTES) && ((attr & FILE_ATTRIBUTE_DIRECTORY) == 0);
}
#else
bool IsFileExist(char* path)
{
	DWORD attr = GetFileAttributes(path);
	return (attr != INVALID_FILE_ATTRIBUTES) && ((attr & FILE_ATTRIBUTE_DIRECTORY) == 0);
}
#endif

bool IsFileExist(LPCTSTR path)
{
	DWORD attr = GetFileAttributes(path);
	return (attr != INVALID_FILE_ATTRIBUTES) && ((attr & FILE_ATTRIBUTE_DIRECTORY) == 0);
}

#ifdef UNICODE
bool IsDirectoryExist(char* path)
{
	TCHAR tpath[MAX_PATH];
	MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED, path, -1, tpath, MAX_PATH);

	DWORD attr = GetFileAttributes(tpath);
	return (attr != INVALID_FILE_ATTRIBUTES) && (attr & FILE_ATTRIBUTE_DIRECTORY);
}
#endif

bool IsDirectoryExist(LPCTSTR path)
{
	DWORD attr = GetFileAttributes(path);
	return (attr != INVALID_FILE_ATTRIBUTES) && (attr & FILE_ATTRIBUTE_DIRECTORY);
}

int DeleteAll(LPCTSTR szDir, int recur)
{
	HANDLE hSrch;
	WIN32_FIND_DATA wfd;
	int res = 1;

	TCHAR DelPath[MAX_PATH];
	TCHAR FullPath[MAX_PATH];
	TCHAR TempPath[MAX_PATH];

	lstrcpy(DelPath, szDir);
	lstrcpy(TempPath, szDir);
	if (lstrcmp(DelPath + lstrlen(DelPath) - 4, _T("\\*.*")) != 0)
		lstrcat(DelPath, _T("\\*.*"));

	hSrch = FindFirstFile(DelPath, &wfd);
	if (hSrch == INVALID_HANDLE_VALUE)
	{
		if (recur > 0)
			RemoveDirectory(TempPath);

		return -1;
	}
	while (res)
	{
		wsprintf(FullPath, _T("%s\\%s"), TempPath, wfd.cFileName);

		if (wfd.dwFileAttributes & FILE_ATTRIBUTE_READONLY)
		{
			SetFileAttributes(FullPath, FILE_ATTRIBUTE_NORMAL);
		}

		if (wfd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
		{
			if (lstrcmp(wfd.cFileName, _T(".")) && lstrcmp(wfd.cFileName, _T("..")))
			{
				recur++;
				DeleteAll(FullPath, recur);
				recur--;
			}
		}
		else
		{
			DeleteFile(FullPath);
		}
		res = FindNextFile(hSrch, &wfd);
	}
	FindClose(hSrch);

	if (recur > 0)
		RemoveDirectory(TempPath);

	return 0;
}

void ChopOffTrailing(CString& path)
{
	CString inPath = path;
	inPath.TrimRight();
	CString tmp;

	int iLastSlashPos = inPath.ReverseFind('\\');
	if (iLastSlashPos == -1)
	{
		iLastSlashPos = inPath.ReverseFind('/');
	}

	if (iLastSlashPos != -1)
	{
		if (iLastSlashPos == inPath.GetLength() - 1)
		{
			path = inPath.Left(iLastSlashPos);

			ChopOffTrailing(path); // in case the incoming path is "C:\temp\\\..."
		}
	}
}


void Bubble_Sort(float arrDirection[], float arrIncidence[], float arrLength[], int parm_count)
{
	//typedef struct
	//{
	//	float fDirection;
	//	float fIncidence;
	//	float fLength;
	//}AngLength;

	int i, j;
	int comparison_count = 0;
	//AngLength temp;
	float fDirection;
	float fIncidence;
	float fLength;

	for (i = 0; i < parm_count - 1; i++) 
	{
		for (j = 0; j < parm_count - 1 - i; j++) 
		{
			comparison_count++;
			if (arrLength[j]< arrLength[j + 1])
			{
				fDirection = arrDirection[j];
				fIncidence = arrIncidence[j];
				fLength = arrLength[j];

				arrDirection[j] = arrDirection[j + 1];
				arrIncidence[j] = arrIncidence[j + 1];
				arrLength[j] = arrLength[j + 1];

				arrDirection[j + 1] = fDirection;
				arrIncidence[j + 1] = fIncidence;
				arrLength[j + 1] = fLength;

			}
		}
	}
}


void Quick_Sort(float numbers[], int left, int right)
{
	// 피봇을 기준으로 왼쪽에는 피봇보다 작거나 같은 값만 저장
	if (left < 0 || right < 1)
		return;

	float pivot, l_hold, r_hold;
	l_hold = left;
	r_hold = right;
	pivot = numbers[left]; // left번째 원소를 피봇으로 선택
	while (left < right)
	{
		// 값이 선택한 피봇과 같거나 크다면, 이동할 필요가 없다
		while ((numbers[right] >= pivot) && (left < right))
			right--;

		if (left != right) {
			numbers[left] = numbers[right];
		}

		// 왼쪽부터 현재 위치까지 값을 읽어들이면서 피봇보다 큰 값이 있다면, 이동.
		while ((numbers[left] <= pivot) && (left < right))
			left++;

		if (left != right) {
			numbers[right] = numbers[left];
			right--;
		}
	}

	// 모든 스캔이 끝났다면, 피봇값을 현재 위치에 입력한다.
	numbers[left] = pivot;
	pivot = left;
	left = l_hold;
	right = r_hold;

	// 재귀호출
	if (left < pivot)
		Quick_Sort(numbers, left, pivot - 1);
	if (right > pivot)
		Quick_Sort(numbers, pivot + 1, right);
}



void UtilsSaveImg(const char* folderPath, const char* imgName, cv::Mat& img)
{
	char fullpath[1024];
	snprintf(fullpath, sizeof(fullpath), "%s\\%s", folderPath, imgName);
	cv::imwrite(fullpath, img);
}


void UtilsShowImg_Trackbar(const CString& trackbarName, int value, int count, cv::Mat& srcImg, cv::Mat& outImg, bool bStop/* = true*/)
{
	cv::namedWindow("TrackBar");
	cv::createTrackbar(GetCStringToCvStr(trackbarName), "TrackBar", &value, count, OnTrackbarCallback,(void*)&srcImg);
	cv::setTrackbarPos(GetCStringToCvStr(trackbarName), "TrackBar", value);//초기 위치설정
	outImg = srcImg.clone();
	//cv::imshow("TrackBar", outImg);
	if (bStop)
	{
		cv::waitKey(0);
		cv::destroyWindow("TrackBar");
	}
	else
	{
		cv::waitKey(0);
	}
}

void UtilsShowImg(const char* name, cv::Mat& img, bool bStop /*= true*/)
{
	if (img.empty())
	{
		AfxMessageBox(_T("이미지가 없습니다."));
		return;
	}

	cv::imshow(name, img);

	if (bStop)
	{
		cv::waitKey(0);
		cv::destroyWindow(name);
	}
	else
	{
		cv::waitKey(0);
	}
}



void UtilsPosText(cv::Mat& img, const char* pText, int x, int y)
{
	std::string text = pText;
	cv::Point position(x, y);  // 원하는 위치
	const double fontScale = 0.35;
	cv::Scalar color = CV_RGB(255, 250, 240);//플로럴 화이트
	const int thickness = 1;

	// 텍스트 그리기
	cv::putText(img, text, position, cv::FONT_HERSHEY_SIMPLEX, fontScale, color, thickness);
}

void UtilsDrawRect(cv::Mat& img, cv::Rect rectROI)
{
	cv::Point lt(rectROI.x, rectROI.y); //좌상단
	cv::Point rb(rectROI.x + rectROI.width, rectROI.y + rectROI.height);//우하단
	cv::Scalar color = CV_RGB(242, 186, 201);//연핑크
	const int thickness = 1;

	cv::rectangle(img, lt, rb, CV_RGB(242, 186, 201), 1);
}

cv::Mat ZoomImg(cv::Mat& img, int nSize)
{
	resize(img, img, cv::Size(img.cols * nSize, img.rows * nSize));
	return img;
}

void SetImageROI(cv::Mat& img, cv::Rect rectROI)
{
	if (img.cols < rectROI.x + rectROI.width || img.rows < rectROI.y + rectROI.height)
	{
		CString strMsg;
		strMsg.Format(_T("GzUtils_SetImageROI(): image(w=%d h=%d), rect(x=%d y=%d w=%d h=%d)", img.cols, img.rows, rectROI.x, rectROI.y, rectROI.width, rectROI.height));

		return;
	}

	cv::Mat ROIArea = img(rectROI).clone();

}

cv::Mat CImageToMat(CImage& img)
{
	int width = img.GetWidth();
	int height = img.GetHeight();
	int pitch = img.GetPitch(); // 픽셀 행의 길이 (음수일 수 있음)
	
	int bpp = img.GetBPP();// CImage의 비트 깊이 확인 (보통 24 또는 32)
	cv::Mat mat;
	if (bpp == 32) {
		// 32비트 CImage (BGRA)
		mat = cv::Mat(height, width, CV_8UC4, img.GetBits(), pitch);
	}
	else if (bpp == 24) {
		// 24비트 CImage (BGR)
		mat = cv::Mat(height, width, CV_8UC3, img.GetBits(), pitch);
	}
	else if (bpp == 8) {
		// 8비트 그레이스케일
		mat = cv::Mat(height, width, CV_8UC1, img.GetBits(), pitch);
	}

	// CImage는 원점이 좌하단인 경우가 있어 뒤집혀 보일 수 있음 (필요시 반전)
	// mat = cv::Mat(mat.rows, mat.cols, mat.type(), cImage.GetBits(), pitch);
	// cv::flip(mat, mat, 0); // 상하 반전이 필요하면 주석 해제

	// 데이터 복사본 생성 (원본 CImage가 해제되어도 Mat을 유지하려면)
	return mat.clone();
}

void CImageToMat(const CImage& cImg, cv::Mat& dstImg)
{
	int width = cImg.GetWidth();
	int height = cImg.GetHeight();
	int pitch = cImg.GetPitch(); // 픽셀 행의 길이 (음수일 수 있음)
	BYTE* bits = (BYTE*)cImg.GetBits();//비트맵 버퍼에 Mat 데이터 복사
	// CImage의 비트 깊이 확인 (보통 24 또는 32)
	int bpp = cImg.GetBPP();

	if (bpp == 32) {
		// 32비트 CImage (BGRA)
		dstImg = cv::Mat(height, width, CV_8UC4, bits, pitch);
	}
	else if (bpp == 24) {
		// 24비트 CImage (BGR)
		dstImg = cv::Mat(height, width, CV_8UC3, bits, pitch);
	}
	else if (bpp == 8) {
		// 8비트 그레이스케일
		dstImg = cv::Mat(height, width, CV_8UC1, bits, pitch);
	}

	// CImage는 원점이 좌하단인 경우가 있어 뒤집혀 보일 수 있음 (필요시 반전)
	// mat = cv::Mat(mat.rows, mat.cols, mat.type(), cImage.GetBits(), pitch);
	// cv::flip(mat, mat, 0); // 상하 반전이 필요하면 주석 해제

}

void MatToCImage(const cv::Mat& mat, CImage& img)
{
	img.Destroy();

	int width = mat.cols;
	int height = mat.rows;
	int bpp = mat.channels() * 8;

	img.Create(width, height, bpp);

	BYTE* dst = (BYTE*)img.GetBits();
	int pitch = img.GetPitch();

	for (int y = 0; y < height; y++)
	{
		memcpy(dst + y * pitch,	mat.ptr(y),	width * mat.channels());
	}
}

/// <summary>
/// 3D 회전 변환을 이용해 2D 이미지를 회전
/// </summary>
/// <param name="src_image"> 회전할 원본 이미지 (그레이스케일) </param>
/// <param name="rot_axis"> 회전 축 (3D 벡터) </param>
/// <param name="rot_angle"> 회전 각도 (도를 라디안으로 변환하여 사용) </param>
/// <param name="rot_img"> 회전된 결과 이미지 </param>
void RotatePixelImagePixel(const cv::Mat src_image, cv::Point3f* rot_axis, float rot_angle, cv::Mat& rot_img)
{
	BYTE* src_img_greyvalue;
	src_img_greyvalue = (BYTE*)malloc(src_image.rows * src_image.cols * sizeof(BYTE));

	cv::Mat rot_img_test = src_image.clone();
	rot_angle = (float)rot_angle * DEG2RAD;

	//1. 그레이스케일 값 복사
	for (int y = 0; y < src_image.rows; y = y++)
	{
		BYTE* ptr = (BYTE*)(src_image.data + y * src_image.cols);
		for (int x = 0; x < src_image.cols; x++)
		{
			src_img_greyvalue[y * src_image.cols + x] = ptr[x];
		}
	}

	float refrt11, refrt12, refrt13, refrt21, refrt22, refrt23, refrt31, refrt32, refrt33;
	//	printf("%f %f %f \n\r",rot_axis->x,rot_axis->y,rot_axis->z );

	//2. 로들리게스 회전 공식
	refrt11 = rot_axis->x * rot_axis->x * (1 - cos(rot_angle)) + cos(rot_angle);
	refrt12 = rot_axis->x * rot_axis->y * (1 - cos(rot_angle)) - rot_axis->z * sin(rot_angle);
	refrt13 = rot_axis->x * rot_axis->z * (1 - cos(rot_angle)) + rot_axis->y * sin(rot_angle);

	refrt21 = rot_axis->x * rot_axis->y * (1 - cos(rot_angle)) + rot_axis->z * sin(rot_angle);
	refrt22 = rot_axis->y * rot_axis->y * (1 - cos(rot_angle)) + cos(rot_angle);
	refrt23 = rot_axis->y * rot_axis->z * (1 - cos(rot_angle)) - rot_axis->x * sin(rot_angle);

	refrt31 = rot_axis->x * rot_axis->z * (1 - cos(rot_angle)) - rot_axis->y * sin(rot_angle);
	refrt32 = rot_axis->y * rot_axis->z * (1 - cos(rot_angle)) + rot_axis->x * sin(rot_angle);
	refrt33 = rot_axis->z * rot_axis->z * (1 - cos(rot_angle)) + cos(rot_angle);

	float ref_radius;
	ref_radius = (src_image.rows) / 2;

	//3. 결과 이미지 초기화
	for (int y = 0; y < rot_img_test.rows; y++)
	{
		BYTE* ptr = (BYTE*)(rot_img_test.data + y * rot_img_test.cols);
		for (int x = 0; x < rot_img_test.cols; x++)
		{
			ptr[x] = 0;
		}
	}
	int _x = 0;
	int _y = 0;
	int ref_img_greyvalue_idx = 0;
	int ref_w = rot_img_test.cols;
	int Gray_1 = 0;
	int Gray_2 = 0;
	int Gray_3 = 0;
	int Gray_4 = 0;

	//4. 회전 변환 및 역변환 (회전 전 3D 좌표)을 통해 원본 이미지 상의 좌표를 계산.
	for (int y = 0; y < rot_img_test.rows; y = y++)
	{
		BYTE* ptr = (BYTE*)(rot_img_test.data + y * rot_img_test.cols);
		for (int x = 0; x < rot_img_test.cols; x++)
		{
			int k;
			k = (x - ref_radius) * (x - ref_radius) + (y - ref_radius) * (y - ref_radius);

			if (k <= (ref_radius * ref_radius))
			{
				float temp_x, temp_y, temp_z;//rot_img의 3D좌표점 temp_x, temp_y, temp_z
				float inv_rot_temp_x, inv_rot_temp_y, inv_rot_temp_z;//rot_img의 inv회전 3D좌표
				int inv_rot_temp_2dx, inv_rot_temp_2dy;

				//5. 픽셀 (x, y)의 회전 전 3D 좌표를 계산.(4개의 이웃 픽셀 값을 가중 평균하여 회전된 픽셀 값을 계산.)
				temp_x = sqrt(ref_radius * ref_radius - (x - ref_radius) * (x - ref_radius) - (y - ref_radius) * (y - ref_radius));
				temp_y = x - ref_radius;
				temp_z = ref_radius - y;
				//rot_img의 3D좌표점 temp_x, temp_y, temp_z

				inv_rot_temp_x = refrt11 * temp_x + refrt21 * temp_y + refrt31 * temp_z;
				if (inv_rot_temp_x >= 0)
				{
					inv_rot_temp_y = refrt12 * temp_x + refrt22 * temp_y + refrt32 * temp_z;
					inv_rot_temp_z = refrt13 * temp_x + refrt23 * temp_y + refrt33 * temp_z;
					//rot_img의 inv회전 3D좌표

					_x = (int)((inv_rot_temp_y + ref_radius) * 100) - ((int)(inv_rot_temp_y + ref_radius)) * 100;
					_y = (int)((ref_radius - inv_rot_temp_z) * 100) - ((int)(ref_radius - inv_rot_temp_z)) * 100;
					if (_x == 0 && _y == 0)
					{
						inv_rot_temp_2dx = (int)(inv_rot_temp_y + ref_radius);
						inv_rot_temp_2dy = (int)(ref_radius - inv_rot_temp_z);
						if ((inv_rot_temp_2dx >= 0) && (inv_rot_temp_2dy >= 0))
						{
							ptr[x] = src_img_greyvalue[inv_rot_temp_2dy * rot_img_test.cols + inv_rot_temp_2dx];
						}

					}
					else if (_x == 0 && _y > 0)
					{
						inv_rot_temp_2dx = (int)(inv_rot_temp_y + ref_radius);
						inv_rot_temp_2dy = (int)(ref_radius - inv_rot_temp_z);
						ref_img_greyvalue_idx = inv_rot_temp_2dy * ref_w + inv_rot_temp_2dx;

						Gray_1 = src_img_greyvalue[ref_img_greyvalue_idx];
						Gray_2 = src_img_greyvalue[ref_img_greyvalue_idx + ref_w];

						if ((inv_rot_temp_2dx >= 0) && (inv_rot_temp_2dy >= 0))
						{

							ptr[x] = (Gray_1 * (100 - _y) + Gray_2 * _y) / 100;
						}

					}
					else if (_x > 0 && _y == 0)
					{
						inv_rot_temp_2dx = (int)(inv_rot_temp_y + ref_radius);
						inv_rot_temp_2dy = (int)(ref_radius - inv_rot_temp_z);
						ref_img_greyvalue_idx = inv_rot_temp_2dy * ref_w + inv_rot_temp_2dx;
						Gray_1 = src_img_greyvalue[ref_img_greyvalue_idx];
						Gray_2 = src_img_greyvalue[ref_img_greyvalue_idx + 1];
						if ((inv_rot_temp_2dx >= 0) && (inv_rot_temp_2dy >= 0))
						{
							ptr[x] = (Gray_1 * (100 - _x) + Gray_2 * _x) / 100;
						}

					}

					else
					{
						inv_rot_temp_2dx = (int)(inv_rot_temp_y + ref_radius);
						inv_rot_temp_2dy = (int)(ref_radius - inv_rot_temp_z);

						if ((inv_rot_temp_2dx >= 0) && (inv_rot_temp_2dy >= 0))
						{
							ref_img_greyvalue_idx = inv_rot_temp_2dy * ref_w + inv_rot_temp_2dx;
							Gray_1 = src_img_greyvalue[ref_img_greyvalue_idx];
							Gray_2 = src_img_greyvalue[ref_img_greyvalue_idx + 1];
							Gray_3 = src_img_greyvalue[ref_img_greyvalue_idx + ref_w];
							Gray_4 = src_img_greyvalue[ref_img_greyvalue_idx + ref_w + 1];

							ptr[x] = (Gray_1 * (100 - _x) * (100 - _y) + Gray_2 * _x * (100 - _y) + Gray_3 * (100 - _x) * _y + Gray_4 * _x * _y) / 10000;

						}

					}

				}
			}
		}
	}

	rot_img = rot_img_test.clone();
	free(src_img_greyvalue);

}

void RotateImage(const cv::Mat Ori, cv::Mat& Dst, int angle)
{
	int w = Ori.cols;
	int h = Ori.rows;

	cv::Mat rot_mat = cv::Mat(2, 3, CV_32FC1);
	cv::Point2f center;
	center.x = w * 0.5f;
	center.y = h * 0.5f;

	rot_mat = cv::getRotationMatrix2D(center, angle, 1.0); // 메트릭스 변환
	cv::warpAffine(Ori, Dst, rot_mat, Ori.size(), cv::INTER_LINEAR | cv::WARP_FILL_OUTLIERS); // 선형보간
}


/// <summary>
/// IplImage 이미지를 입력받아, 지정된 영역(BallArea) 내에서 회색조 값의 평균값 도출
/// </summary>
/// <param name="pSrc"> 처리할 회색조 이미지 </param>
/// <param name="roiArea"> 사각형 안에서 원을 기준으로 계산 (roi 에 해당) </param>
/// <param name="val"> 회색조 값이 val보다 작은 경우를 필터링 할 조건값 </param>
/// <returns> roiArea를 기준으로 계산하여 회색조 값이 특정 조건(val미만)을 충족하는 픽셀들의 평균값 도출. </returns>
BYTE GetImgGrayAvr(const cv::Mat& src, cv::Rect& roiArea, int val)
{
	int nAccum = 0;
	int nCnt = 0;
	BYTE* pPos;

	//1. BallArea가 이미지 경계를 넘지 않도록 경계 설정
	int nBallHeight = roiArea.y + roiArea.height;
	if (nBallHeight > 1087)
		nBallHeight = 1087;

	int nBallWidth = roiArea.x + roiArea.width;
	if (nBallWidth > 2047)
		nBallWidth = 2047;

	//2. 원의 중심 및 반지름 계산 (순회 조건 : 원 내부)
	int nDist = 0;
	int nRadius = (roiArea.width / 2);
	int nRadiusSq = nRadius * nRadius;
	int nCenterX = roiArea.x + nRadius;
	int nCenterY = roiArea.y + nRadius;
	int nTmpX = 0;
	int nTmpY = 0;

	//3. 픽셀 순회
	for (int j = roiArea.y; j < nBallHeight; ++j)
	{
		pPos = const_cast<BYTE*>(src.ptr<BYTE>(j));
		for (int i = roiArea.x; i < nBallWidth; ++i)
		{

			nTmpX = i - nCenterX;
			nTmpY = j - nCenterY;
			nDist = nTmpX * nTmpX + nTmpY * nTmpY;

			// 원 내부 조건
			if (nDist < nRadiusSq)//) && ((int)pPos[i]>val))
			{
				if ((int)pPos[i] < val)// 회색조 값이 val보다 작은 경우
				{
					nAccum += (int)pPos[i];// 누적
					++nCnt;// 카운트 증가
				}
			}

		}
	}

	if (nCnt == 0) {
		return 0;//유효한 픽셀이 없으면 0을 반환
	}

	//4. 결과 계산
	nAccum = nAccum / nCnt;

	return (BYTE)nAccum;

}

bool FindThresholdLowerRatio(const cv::Mat& imgSrc, double ratio, BYTE* Thres)
{
	if (imgSrc.empty())
	{
		//MSG_INFO(_T("CFindBall::FindThreshold_TopRatio() src is empty"));
		return false;
	}

	int nHeight = imgSrc.rows;
	int nWidth = imgSrc.cols;
	if ((nHeight * nWidth)<100)
	{
		return false;
	}

	int nHist[256];//밝기는 0~255까지 단계로 있음! nHist[0]는 0단계 밝기(가장 어두움), nHist[10]는 10단계 밝기..nHist[255]는 255단계(가장 밝음)
	memset(nHist, 0, sizeof(int) * 256);

	BYTE* pPos;// 픽셀 접근용 포인터
	// 1단계: 입력 영상의 픽셀 값을 이용해 히스토그램 계산
	for (int i = 0; i < nHeight; ++i)
	{
		pPos = (BYTE*)(imgSrc.row(i).data); // i번째 행 데이터 시작 주소
		for (int j = 0; j < nWidth; ++j)
		{
			//해당 영상 픽셀이 가진 밝기값( pPos[j] == 밝기단계값 )을 전수조사하여, 해당 밝기단계값을 가진 픽셀개수가 몇개인지알아냄.  
			nHist[pPos[j]] += 1; // 해당 픽셀 밝기값 빈도 증가 (각단계
		}
	}

	// 2단계: 가장 어두운 단계부터 시작하여 전체의 ratio%넘지 않도록 누적합산...
	int nRatioArea = (int)((double)(nHeight * nWidth) * (ratio / 100.0)); // 전체 픽셀 중 하위 ratio% 개수 (ratio%비율의 픽셀개수)
	int nAccum = 0;// 누적 픽셀 수
	int nIdx = 0;// 하위 ratio% 밝기단계값 중 가장 밝은 값 (최저 인덱스)
	for (int i = 0; i < 256; ++i)//i== 밝기값
	{
		//가장 어두운 단계부터 시작하여 전체의 ratio%넘지 않도록 누적합산...
		if (nAccum < nRatioArea)
		{
			nAccum += nHist[i]; // 누적 증가 (해당 밝기단계값을 가진 픽셀개수 누적 합)
			nIdx = i;// 하위 ratio% 밝기단계값 중 가장 밝은 값 기록
			*Thres = i;
			//한 밝기 값에 너무 몰려있는 것을 제외하기 위해 break 를 안함!!
		}
	}

	// 최저 인덱스가 0이면 최소 1로 설정
	if (nIdx == 0)
		nIdx = 1;

	// 3단계: 하위 밝기 평균 계산 (dMin)
	nAccum = 0;//초기화
	int nCnt = 0;
	for (int i = 0; i < nIdx; ++i)
	{
		//	if (nAccum < nRatioArea) 이것땜에 필터링 된것도 여기서는 포함
		nAccum += (nHist[i] * i); // 빈도 합산 * 밝기값!!! (== 넓이)
		nCnt += nHist[i]; // 빈도 합산 다시함 
	}

	//밝기 평균 계산
	double dAvg = (double)nAccum / (double)nCnt;

	return true;

}



bool FindThresholdUpperRatio(const cv::Mat& imgSrc, double ratio, BYTE* Thres)
{

	if (imgSrc.empty())
	{
		//MSG_INFO(_T("CFindBall::FindThreshold_TopRatio() src is empty"));
		return false;
	}

	int nHeight = imgSrc.rows;
	int nWidth = imgSrc.cols;
	if ((nHeight * nWidth) < 100)
	{
		return false;
	}

	int nHist[256];//밝기는 0~255까지 단계로 있음! nHist[0]는 0단계 밝기(가장 어두움), nHist[10]는 10단계 밝기..nHist[255]는 255단계(가장 밝음)
	memset(nHist, 0, sizeof(int) * 256);

	BYTE* pPos;// 픽셀 접근용 포인터
	// 1단계: 입력 영상의 픽셀 값을 이용해 히스토그램 계산
	for (int i = 0; i < nHeight; ++i)
	{
		pPos = (BYTE*)(imgSrc.row(i).data); // i번째 행 데이터 시작 주소
		for (int j = 0; j < nWidth; ++j)
		{
			//해당 영상 픽셀이 가진 밝기값( pPos[j] == 밝기단계값 )을 전수조사하여, 해당 밝기단계값을 가진 픽셀개수가 몇개인지알아냄.  
			nHist[pPos[j]] += 1; // 해당 픽셀 밝기값 빈도 증가
		}
	}

	int nRatioArea = (int)((double)(nHeight * nWidth) * (ratio / 100.0)); // 전체 픽셀 중 상위 ratio% 개수 (ratio%비율의 픽셀개수)
	int nAccum = 0;// 누적 픽셀 수
	int nIdx = 0;// 상위 ratio% 밝기단계값 중 가장 밝은 값 (최저 인덱스)
	for (int i = 255; i >= 0; --i)//i== 밝기값
	{
		//가장 밝은 단계부터 시작하여 전체의 ratio%넘지 않도록 누적합산...
		if (nAccum < nRatioArea)
		{
			nAccum += nHist[i]; // 누적 증가 (해당 밝기단계값을 가진 픽셀개수 누적 합)
			nIdx = i;// 상위 ratio% 밝기단계값 중 가장 밝은 값 기록
			*Thres = i;
			//한 밝기 값에 너무 몰려있는 것을 제외하기 위해 break 를 안함!!
		}
	}

	if (nIdx == 0)
		nIdx = 255;

	// 3단계: 하위 밝기 평균 계산 (dMin)
	nAccum = 0;//초기화
	int nCnt = 0;
	for (int i = 0; i < nIdx; ++i)
	{
		//	if (nAccum < nRatioArea) 이것땜에 필터링 된것도 여기서는 포함
		nAccum += (nHist[i] * i); // 빈도 합산 * 밝기값!!! (== 넓이)
		nCnt += nHist[i]; // 빈도 합산 다시함 
	}

	//밝기 평균 계산
	double dAvg= (double)nAccum / (double)nCnt;

	return true;
}

bool HistogramStretch(const cv::Mat& imgSrc, cv::Mat& imgDst,int dBottomR)
{
	if (imgSrc.empty())
	{
		AfxMessageBox(_T("CFindBall::HistogramStretch() pSrc == NULL"));
		return false;
	}	
	
	cv::Mat copyimgSrc = imgSrc.clone();
	int nHeight = imgSrc.rows;
	int nWidth = imgSrc.cols;
	imgDst = cv::Mat::zeros(nHeight,nWidth, imgSrc.type());

	int nHist[256];//밝기는 0~255까지 단계로 있음! nHist[0]는 0단계 밝기(가장 어두움), nHist[10]는 10단계 밝기..nHist[255]는 255단계(가장 밝음)
	memset(nHist, 0, sizeof(int) * 256);

	BYTE* pPos;// 픽셀 접근용 포인터
	// 1단계: 입력 영상의 픽셀 값을 이용해 히스토그램 계산
	for (int i = 0; i < nHeight; ++i)
	{
		pPos = (BYTE*)(copyimgSrc.row(i).data); // i번째 행 데이터 시작 주소
		for (int j = 0; j < nWidth; ++j)
		{
			//해당 영상 픽셀이 가진 밝기값( pPos[j] == 밝기단계값 )을 전수조사하여, 해당 밝기단계값을 가진 픽셀개수가 몇개인지알아냄.  
			nHist[pPos[j]] += 1; // 해당 픽셀 밝기값 빈도 증가
		}
	}

	// 2단계: 하위분포 15% 구간을 기준으로 명암 하한값(dMin) 계산
	//double dBottomR = 10;// 하위분포 15% 비율의미
	int nNumBottom = (int)((double)(nHeight * nWidth) * (dBottomR / 100.0)); // 전체 픽셀 중 하위분포 15% 개수(15%비율의 픽셀개수)
	int nBoAccum = 0;// 누적 픽셀 수
	int nBoIdx = 0;// 하위분포 15% 밝기단계값 중 가장 밝은 값(최저 인덱스)
	for (int i = 0; i < 256; ++i)//i== 밝기값
	{
		//가장 어두운 밝기 단계부터 시작하여 전체의 15%넘지 않도록 누적합산...
		if (nBoAccum < nNumBottom)
		{
			nBoAccum += nHist[i]; // 누적 증가 (해당 밝기단계값을 가진 픽셀개수 누적 합)
			nBoIdx = i;// 하위 15% 밝기단계값 중 가장 밝은 값 기록
			//한 밝기 값에 너무 몰려있으면 그건 제외하기위해 break 를 안함!!
		}
	}

	// 최저 인덱스가 0이면 최소 1로 설정
	if (nBoIdx == 0)
		nBoIdx = 1;


	// 3단계: 하위 밝기 평균 계산 (dMin)
	nBoAccum = 0;//초기화
	int nNumBo = 0;
	for (int i = 0; i < nBoIdx; ++i)
	{
		//	if (nBoAccum < nNumBottom) 이것땜에 필터링 된것도 여기서는 포함
		nBoAccum += nHist[i] * i; // 빈도 합산 * 밝기값!!! (== 넓이)
		nNumBo += nHist[i]; // 빈도 합산 다시함 
	}

	// 하위 15% 밝기 평균 계산
	double dMin = (double)nBoAccum / (double)nNumBo;

	// 4단계: 상한값(dMax) = dMin + 20 (임의 고정값)
	double dMax = dMin + (dMin* dMin);
	double dSub = dMax - dMin;

	// 5단계: 영상 전체 픽셀을 선형 변환 (명암 대비 확장)
	int nVal;
	for (int i = 0; i < nHeight; ++i)
	{
		BYTE* pData1 = (BYTE*)copyimgSrc.row(i).data;
		BYTE* pData2 = (BYTE*)imgDst.row(i).data;
		for (int j = 0; j < nWidth; ++j)
		{
			nVal = (int)pData1[j];// 원본 픽셀 값
			nVal = (int)((((double)nVal - (double)dMin) / (double)dSub) * 255);

			if (nVal > 255) nVal = 255;// 상한 클리핑
			else if (nVal < 0) nVal = 0;// 하한 클리핑

			pData2[j] = (BYTE)nVal; // 결과 저장
		}
	}

	return TRUE;
}

bool AdjustBrightnessByLUT(const cv::Mat& srcImage, cv::Mat& outImage,int bright, int contrast)
{
	unsigned char LUT_BRIGHTNESS[256];
	cv::Mat lutMat;

	int tempBright = bright - 100;    // 2번에서 초기값을 100으로 했기때문에 100을 빼줘서 0으로 만든다.
	int tempCon = contrast - 100;   // 아래 수식 계산시 편합니다

	outImage = srcImage.clone();  // 원본영상과 동일한 영상생성
	lutMat = cv::Mat(1, 256, CV_8UC1, LUT_BRIGHTNESS);


	if (tempCon > 0)
	{
		float a, b, delta;
		if (tempCon >= 100)
		{
			delta = 127.0f;
			a = 255.0f;
			b = a * (tempBright - delta);
		}
		else
		{
			delta = 127.0f * ((float)tempCon * 0.01f);
			a = 255.0f / (255.0f - delta * 2.0f);
			b = a * (tempBright - delta);
		}
		//      float delta = 127.*tempCon/100;
		//      float a = 255./(255. - delta*2);
		//      float b = a*(tempBright - delta);
		for (int i = 0; i < 256; i++)
		{
			int v = cvRound((double)(a * i + b));
			if (v < 0)
				v = 0;
			if (v > 255)
				v = 255;
			LUT_BRIGHTNESS[i] = (unsigned char)v;
		}
	}
	else
	{
		float delta = -128.0f * ((float)tempCon * 0.01f);
		float a = (256.0f - delta * 2.0f) / 255.0f;
		float b = a * tempBright + delta;
		for (int i = 0; i < 256; i++)
		{
			int v = cvRound((double)(a * i + b));
			if (v < 0)
				v = 0;
			if (v > 255)
				v = 255;
			LUT_BRIGHTNESS[i] = (unsigned char)v;
		}
	}

	cv::LUT(srcImage, lutMat, outImage);
	return true;
}

void SobelEdge(const cv::Mat& srcImage, cv::Mat& outImage)
{
	cv::Mat dx,dy,fmag,mag,edge;
	cv::Sobel(srcImage,dx,CV_32FC1,1,0);//미분
	cv::Sobel(srcImage,dy,CV_32FC1,0,1);//미분
	cv::magnitude(dx,dy,fmag); //그래디언트 크기 계산
	fmag.convertTo(mag,CV_8UC1);
	edge = mag > 100;// 그래디언트 크기를 임계값으로 이용하여 에지 판별

	outImage = edge.clone();
}


int AdjustBallBrightnessByBackground(cv::Mat& imgSrc, cv::Point center, int radius)
{
	if (imgSrc.type() != CV_8UC1)
	{
		AfxMessageBox(_T("AdjustBallBrightnessByBackground [imgSrc must be CV_8UC1]"));
		return 0;
	}

	int ballX = center.x - radius - 10;
	int ballY = center.y - radius - 10;
	cv::Rect ballROI = cv::Rect(ballX, ballY, radius * 2 + 20, radius * 2 + 20);//마진 10의 외접사각형
	cv::Mat ballImg = cv::Mat(cv::Size(ballROI.width, ballROI.height), 8, 1);
	ballImg = imgSrc(ballROI).clone();
	cv::Point centerNew;
	centerNew.x = center.x - ballX;
	centerNew.y = center.y - ballY;

	int nAvr = 0;  // 공 내부 평균 밝기
	int nOutSideAvr = 0; //공의 바깥 배경 평균 밝기
	int nOutCnt = 0;

	// 공 중심을 기준으로 수평선(가로선) 방향으로 공 내부 밝기 평균 계산
	for (int i = 0; i < radius * 2; i++)
	{
		int x = centerNew.x - radius + i; // 공 중심에서 왼쪽으로 radius만큼 이동한 지점부터 오른쪽으로 radius만큼 픽셀 인덱스 이동
		if (x < 0 || x >= ballImg.cols)   // 영상의 가로 범위를 벗어나면 스킵
			continue;

		nAvr += ballImg.at<uchar>(centerNew.y, x); // 현재 y(공 중심 세로 좌표)에서 x 위치 픽셀 밝기값 누적
	}

	// (2) 공 외부(배경) 밝기 평균
	for (int i = centerNew.y - radius; i < centerNew.y + radius; i++)
	{
		if (i < 0 || i >= ballImg.rows)   // 영상의 세로 범위를 벗어나면 스킵
			continue;

		for (int j = centerNew.x - radius; j < centerNew.x + radius; j++)
		{
			if (j < 0 || j >= ballImg.cols)  // 영상의 가로 범위를 벗어나면 스킵
				continue;

			// 현재 좌표 (j, i)가 공 중심으로부터 얼마나 떨어져 있는지 계산 (유클리드 거리)
			double dDist = std::sqrt(static_cast<double>((i - centerNew.y) * (i - centerNew.y) + (j - centerNew.x) * (j - centerNew.x)));

			if (dDist > radius)  //  공 밖(배경)만 조사!
			{
				nOutSideAvr += ballImg.at<uchar>(i, j); // 해당 픽셀 밝기 누적
				nOutCnt++;  // 누적한 픽셀 개수 증가
			}
		}
	}

	if (nOutCnt == 0)
		nOutSideAvr = 0;

	nOutSideAvr /= nOutCnt;

	//원 까맣게 색칠하기
	//cv::circle(imgSrc, center, radius, nOutSideAvr, -1);

	return nOutSideAvr;
}

void PixelIntensity(const cv::Mat& srcImage)
{
	cv::Mat grayImgSrc = srcImage.clone();
	cv::Mat copyImgSrc = srcImage.clone();
	//outImage = srcImage.clone();

	if (srcImage.type() == CV_8UC1)
		cv::cvtColor(copyImgSrc, copyImgSrc, cv::COLOR_GRAY2BGR);
	else
		cv::cvtColor(grayImgSrc, grayImgSrc, cv::COLOR_BGR2GRAY);

	int nHeight = srcImage.rows;
	int nWidth = srcImage.cols;
	cv::resize(copyImgSrc, copyImgSrc,cv::Size(nWidth * 10, nHeight * 10),0, 0, cv::INTER_NEAREST);


	for (int y = 0; y < nHeight; ++y)
	{
		for (int x = 0; x < nWidth; ++x)
		{
			uchar val = grayImgSrc.at<uchar>(y, x);
			//printf("%d\n", val);
			cv::putText(copyImgSrc,std::to_string(val),cv::Point(x * 10 + 2, y * 10 + 10 - 2),cv::FONT_HERSHEY_PLAIN,0.7,cv::Scalar(0, 255, 0),1);
		}
	}
	
	UtilsShowImg("Pixel Intensity", copyImgSrc);
	copyImgSrc.release();
}

void GatherImages(cv::Mat& dst, const  cv::Mat& src1, const  cv::Mat& src2, int mode) // mode 0: horizontal, 1: vertical
{
	int chartW = src1.cols;
	int chartH = src1.rows;

	int dstW = (mode) ? chartW : chartW * 2;
	int dstH = (mode) ? chartH * 2 : chartH;

	dst = cv::Mat(dstW, dstH, src1.type(), 3);

	cv::Mat roi = dst(cv::Rect(0, 0, chartW, chartH));
	src1.copyTo(roi);//cvCopyImage(src1, *dst);
	roi = dst(cv::Rect(((mode) ? 0 : chartW), ((mode) ? chartH : 0), chartW, chartH));
	src2.copyTo(roi);

	return;
}

void DrawBarChart(cv::Mat* img, int scaleX, int scaleY, float Data[], int numData, int maxData, int interestingIndex)
{
	int Lmargin = 20;
	int Rmargin = 20;
	int Umargin = 20;
	int Dmargin = 20;
	int width = Lmargin + numData * scaleX + Rmargin;
	int height = Umargin + maxData * scaleY + Dmargin;

	if (img == NULL)
	{
		AfxMessageBox(_T("DrawBarChart img NULL"));
	}

	*img = cv::Mat(width, height, CV_8UC3);
	img->setTo(CV_RGB(255, 255, 255));

	int AxisThick = 1;
	cv::Point ptOrigin = cv::Point(Lmargin, height - Dmargin);
	
	// X-axis
	cv::line(*img, cv::Point(ptOrigin.x - AxisThick, ptOrigin.y + AxisThick), cv::Point(ptOrigin.x + numData * scaleX, ptOrigin.y + AxisThick), CV_RGB(0, 0, 0), AxisThick);
	cv::line(*img, cv::Point(ptOrigin.x - AxisThick, ptOrigin.y - maxData * scaleY - 1), cv::Point(ptOrigin.x + numData * scaleX, ptOrigin.y - maxData * scaleY - 1), CV_RGB(200, 200, 200), AxisThick);	
	// Y-axis
	cv::line(*img, cv::Point(ptOrigin.x - AxisThick, ptOrigin.y + AxisThick), cv::Point(ptOrigin.x - AxisThick, ptOrigin.y - maxData * scaleY), CV_RGB(0, 0, 0), AxisThick);
	cv::line(*img, cv::Point(ptOrigin.x + numData * scaleX + 1, ptOrigin.y + AxisThick), cv::Point(ptOrigin.x + numData * scaleX + 1, ptOrigin.y - maxData * scaleY), CV_RGB(200, 200, 200), AxisThick);


	// Draw Bar
	for (int i = 0; i < numData; i++)
	{
		int barX = ptOrigin.x + i * scaleX;
		int barY = ptOrigin.y - Data[i] * scaleY;
		cv::Scalar color;
		if (i > 0 && i == interestingIndex)
			color = CV_RGB(250, 0, 0);
		else 
			color = CV_RGB(100, 200, 0);

		cv::rectangle(*img, cv::Point(barX, ptOrigin.y), cv::Point(barX + scaleX, barY), color, 1);
	}

	return;
}

// (-)성분 있는경우
void DrawBarChart2(cv::Mat* img, int scaleX, int scaleY, float Data[], int numData, int maxData, int interestingIndex)
{
	int Lmargin = 20;
	int Rmargin = 20;
	int Umargin = 20;
	int Dmargin = 20;
	int width = Lmargin + numData * scaleX + Rmargin;
	int height = Umargin + maxData * scaleY * 2 + Dmargin;

	if (img == NULL)
	{
		AfxMessageBox(_T("DrawBarChart img NULL"));
	}

	*img = cv::Mat(width, height, CV_8UC3);
	img->setTo(CV_RGB(255, 255, 255));

	int AxisThick = 1;
	cv::Point ptOrigin = cv::Point(Lmargin, height - Dmargin - maxData * scaleY);
	// X-axis
	cv::line(*img, cv::Point(ptOrigin.x - AxisThick, ptOrigin.y), cv::Point(ptOrigin.x + numData * scaleX, ptOrigin.y), CV_RGB(0, 0, 0), AxisThick);
	// Y-axis
	cv::line(*img, cv::Point(ptOrigin.x - AxisThick, ptOrigin.y + maxData * scaleY), cv::Point(ptOrigin.x - AxisThick, ptOrigin.y - maxData * scaleY), CV_RGB(0, 0, 0), AxisThick);


	// Draw Bar
	for (int i = 0; i < numData; i++)
	{
		int barX = ptOrigin.x + i * scaleX;
		int barY = ptOrigin.y - Data[i] * scaleY;
		cv::Scalar color;
		if (i == interestingIndex)
			color = CV_RGB(250, 0, 0);
		else
			color = CV_RGB(100, 200, 0);

		cv::rectangle(*img, cv::Point(barX, ptOrigin.y), cv::Point(barX + scaleX, barY), color, 1);
	}

	return;
}

void DrawPointChart(cv::Mat* img, int scaleX, int scaleY, float Data1[], float Data2[], int numData, int maxData1, int maxData2, int mode)
{
	int Lmargin = 20;
	int Rmargin = 20;
	int Umargin = 20;
	int Dmargin = 20;
	int width = Lmargin + maxData1 * scaleX + Rmargin;
	int height = Umargin + maxData2 * scaleY + Dmargin;

	if (img == NULL)
	{
		AfxMessageBox(_T("DrawBarChart img NULL"));
	}

	*img = cv::Mat(width, height, CV_8UC3);
	img->setTo(CV_RGB(255, 255, 255));



	int AxisThick = 1;
	cv::Point ptOrigin = cv::Point(Lmargin, height - Dmargin);
	// X-axis
	cv::line(*img, cv::Point(ptOrigin.x - AxisThick, ptOrigin.y + AxisThick), cv::Point(ptOrigin.x + maxData1 * scaleX, ptOrigin.y + AxisThick), CV_RGB(0, 0, 0), AxisThick);
	cv::line(*img, cv::Point(ptOrigin.x - AxisThick, ptOrigin.y - maxData2 * scaleY - 1), cv::Point(ptOrigin.x + maxData1 * scaleX, ptOrigin.y - maxData2 * scaleY - 1), CV_RGB(150, 150, 150), AxisThick);
	// Y-axis
	cv::line(*img, cv::Point(ptOrigin.x - AxisThick, ptOrigin.y + AxisThick), cv::Point(ptOrigin.x - AxisThick, ptOrigin.y - maxData2 * scaleY), CV_RGB(0, 0, 0), AxisThick);
	cv::line(*img, cv::Point(ptOrigin.x + maxData1 * scaleX + 1, ptOrigin.y + AxisThick), cv::Point(ptOrigin.x + maxData1 * scaleX + 1, ptOrigin.y - maxData2 * scaleY), CV_RGB(150, 150, 150), AxisThick);


	// Draw Point
	cv::Point pt, pt_pre;
	for (int i = 0; i < numData; i++)
	{
		pt = cv::Point(ptOrigin.x + Data1[i] * scaleX, ptOrigin.y - Data2[i] * scaleY);
		circle(*img, pt, 2, CV_RGB(0, 0, 200), 1);

		// Draw point connection line
		if (mode)
		{
			if (i) {
				line(*img, pt, pt_pre, CV_RGB(i * 2, i * 2, i * 2), 1);
			}

			pt_pre = pt;
		}
	}

	return;
}

void OnTrackbarCallback(int pos, void* userData)
{
	cv::Mat src = *(cv::Mat*)userData;
	if (src.type()!= CV_8UC1)
	{
		cv::cvtColor(src, src, cv::COLOR_BGR2GRAY);
	}
	cv::Mat outImg = src.clone();

	//HistogramStretch(outImg, outImg, pos);
	GETCORE()->RunFuncPtr(outImg, outImg, pos);
	cv::imshow("TrackBar", outImg);

	
	

	//int bSize = pos;
	//if(bSize % 2 == 0)
	//	bSize--;//짝수는 1을 빼서 홀수로!
	//if(bSize < 3)
	//	bSize = 3; //min 설정
	//cv::Mat dst;
	//cv::adaptiveThreshold(src,dst,255, cv::ADAPTIVE_THRESH_GAUSSIAN_C, cv::THRESH_BINARY,bSize,7);
	//cv::imshow("TrackBar",dst);
}

void Ransac(unsigned char* source, int rows, int cols, int val)
{

	double xsave[15] = { 27,86,195,285,348,416,479,550,616,694, 753, 365, 136, 762, 908 };
	//x좌표를 저장
	double ysave[15] = { 389,391,395,402,409,417,412,418,416,429,426, 308,476, 262, 322 };
	//y좌표를 저장

	double save[15] = { 0 }; //중간 매개체 배멸
	double save2[15] = { 0 };
	double save3[15] = { 0 };

	double result[15] = { 0 }; //inlier 좌표들의 거리를 저장
	double result2[15] = { 0 }; //inlier 좌표들을 저장(x)
	double result3[15] = { 0 }; //inlier 좌표들을 저장(y)

	double gradient;//기울기 변수
	double distance;//거리 변수
	double yvalue;//y의 절편 변수

	double gradient2; //최적의 기울기 값 저장
	double yvalue2; //최적의 y절편 값 저장

	int mix = 0; //거리의 합, 평균을 구하고 최저를 구하기 위한 기준변수

	int x1, x2; //난수의 두 좌표 위치를 저장
	int x3, x4; //최적 직선의 두 좌표 위치를 저장

	double sum = 0; //기타 변수들
	int sum2 = 0;
	double sum3 = 0;
	double sum4 = 0;

	int number_of_pixels = rows * cols;
	int i, j, k, g;

	double resultn = 0; //n값을 저장하는 변수

	resultn = log(1 - 0.99) / log(1 - (0.5 * 0.5));//샘플의 수 구하는 공식
	//e값은 좌표를 두번 뽑기 때문에 2제곱이다
	//e의 공식은 (1-8/15), 0.533333 이 나오기 때문에 0.5로 설정

	printf("사용자가 정의한 임계값: %d\n", val);
	printf("Nal: %lf\n", resultn);
	printf("RANSAC %.01f번 반복하면 최적의 직선을 찾마낼 수 있습니다.\n\n", resultn);

	for (i = 0; i < number_of_pixels; i++)
	{
		source[i] = 0; //초기화
	}


	for (i = 0; i < resultn; i++)//N의 숫자만큼만 반복합니다
	{
		x1 = rand() % 15; //0~14까지 배멸인자를 뽑음
		x2 = (rand() % 14 + x1) % 15; //14를 넘머갈 경우, 15의 나눈 나머지를 구하며 1부터 다시시작

		gradient = (ysave[x2] - ysave[x1]) / (xsave[x2] - xsave[x1]); //기울기
		yvalue = ysave[x1] - (gradient * xsave[x1]); //y절편
		if (x1 == x2)
		{
			i--; //같은 값들이 뽑히면, 반복문을 한번 더 증가시킴
		}
		for (k = 0; k < 15; k++) //한 직선과 13개의 점과의 거리계산
		{
			if (k != x1 && k != x2) //같은 두 좌표는 검사안함
			{
				distance = abs(-(xsave[k] * gradient) - yvalue + ysave[k]) / sqrt((gradient * gradient) + 1);
				//거리를 구한다

				if (distance <= val) //거리값을 통해 Inlier와 Outlier를 구분한다.
				{
					save[sum2] = distance; //lnlier
					save2[sum2] = xsave[k]; //x 좌표저장
					save3[sum2] = ysave[k]; //y 좌표저장
					sum2++; //lnlier 갯수 측정

				}
			}
		}
		if (sum2 > mix) //lnlier 갯수가 제일 많을때 저장
		{
			mix = sum2;

			for (j = 0; j < sum2; j++) //갯수만큼 반복하며, 값들을 저장
			{
				result[j] = save[j];
				result2[j] = save2[j];
				result3[j] = save3[j];

			}

			x3 = x1; //좌표 저장
			x4 = x2;
			gradient2 = gradient;
			yvalue2 = yvalue;
		}
		sum2 = 0; //다른 좌표 검사를 위해 초기화
	}
	for (i = 0; result2[i] != 0; i++)
	{

		printf("lnlier: (%.0lf,%.0lf)\n", result2[i], result3[i]);
		printf("직선과 점의 거리: %.0lf\n", result[i]);
	}
	printf("\n");

	printf("해당 직선의 기울기: %.21f, y절편: %.0lf\n", gradient2, yvalue2);
	printf("해당 직선의 좌표: (%.0lf, %.0lf), (%.0lf, %.01f)\n", xsave[x3], ysave[x3], xsave[x4], ysave[x4]);

	for (i = 0; i < cols; i++) //직선의 방정식을 영상에 출력
	{
		sum3 = (gradient2 * i) + yvalue2;

		//printf("%d\n", sum3);
		source[((int)sum3 * cols) + i - cols] = 170;
		source[((int)sum3 * cols) + i] = 170;
		source[((int)sum3 * cols) + i + cols] = 170;
	}
	for (i = 0; i < 15; i++) //r그래프에 점이 잘보이도록, 확대
	{

		sum = (ysave[i] * cols) + xsave[i];
		source[(int)sum - 1] = 255;
		source[(int)sum + 1] = 255;
		source[(int)sum] = 255;
		source[(int)sum - cols] = 255;
		source[(int)sum + cols] = 255;
		source[(int)sum - cols - 1] = 255;
		source[(int)sum + cols - 1] = 255;
		source[(int)sum - cols + 1] = 255;
		source[(int)sum + cols + 1] = 255;
	}
}

int SetTime(char* print_str)
{
	DWORD mTimeMs = -1.0f;
	DWORD mTimeDurTotalMs = -1.0f;

	mTimeMs = timeGetTime();
	mTimeDurTotalMs = 0.0f;
	TRACE("[SET_TIME] %s \n", print_str);
	CString msg;
	msg.Format(_T("[SET_TIME] %s", print_str));
	AfxMessageBox(msg);

	return 1;
}

int GetTimeDur(char* print_str, BOOL bSetTime)
{
	DWORD mTimeMs = -1.0f;
	DWORD mTimeDurTotalMs = -1.0f;

	if (mTimeMs != -1.0f)
	{
		DWORD dur = timeGetTime() - mTimeMs;
		TRACE("[GET_TIME] %s : dur = %d (ms) \n", print_str, dur);
		CString msg;
		msg.Format(_T("[GET_TIME] %s : dur = %d (ms)", print_str, dur));
		AfxMessageBox(msg);
		mTimeDurTotalMs += dur;

		if (bSetTime)
			mTimeMs = timeGetTime();

		return 1;
	}
	else
	{
		AfxMessageBox(_T("[GetTimeDur] Error. Call SetTime First"));
		return 0;
	}
}

int GetTimeTotalDur(char* print_str)
{
	DWORD mTimeMs = -1.0f;
	DWORD mTimeDurTotalMs = -1.0f;

	if (mTimeMs != -1.0f)
	{
		DWORD dur = timeGetTime() - mTimeMs;
		mTimeDurTotalMs += dur;
		TRACE("[GET_TIME_TOTAL] %s : dur = %d (ms) \n", print_str, mTimeDurTotalMs);
		CString msg;
		msg.Format(_T("[GET_TIME_TOTAL] %s : dur = %d (ms)", print_str, mTimeDurTotalMs));
		AfxMessageBox(msg);

		return 1;
	}
	else
	{
		AfxMessageBox(_T("[GetTimeDur] Error. Call SetTime First"));
		return 0;
	}
}

