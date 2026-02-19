#ifndef UTILS_H
#define UTILS_H




 
bool EndsWithNoCase(const CString& s, const CString& suffix);
CString RemoveFileExtension(const CString& fileName);
CString GetFileNameFromPath(const CString& filePath);
CString GetFileMidPath(const CString& fullPath, const CString& rootPath);
CString GetFullPathWithRoot(const CString& fullPath, const CString& rootPath/*, const CString& fileName*/);
char* GetCStringToCharArr(const CString& fullPath);
cv::String GetCStringToCvStr(const CString& fullPath);
CString ConvertPathToSlash(const CString& strPath);

void GetTestImage(cv::Mat* spin_image_set[]);


bool IsFileExist(char* path);
bool IsFileExist(LPCTSTR path);

#ifdef UNICODE
bool IsDirectoryExist(char* path);
#endif
bool IsDirectoryExist(LPCTSTR path);

int DeleteAll(LPCTSTR szDir, int recur);

void ChopOffTrailing(CString& path);

void Bubble_Sort(float arrDirection[], float arrIncidence[], float arrLength[], int parm_count);
void Quick_Sort(float numbers[], int left, int right);

void UtilsSaveImg(const char* folderPath, const char* imgName, cv::Mat& img);
void UtilsShowImg_Trackbar(const CString& trackbarName, int value, int count, cv::Mat& srcImg, cv::Mat& outImg, bool bStop = true);
void UtilsShowImg(const char* name, cv::Mat& img, bool bStop = true);
void UtilsPosText(cv::Mat& img, const char* pPosText, int x, int y);
void UtilsDrawRect(cv::Mat& img, cv::Rect rectROI);
cv::Mat ZoomImg(cv::Mat& img, int nSize);
void SetImageROI(cv::Mat& img, cv::Rect rectROI);
cv::Mat CImageToMat(CImage& img);
void CImageToMat(const CImage& cImg, cv::Mat& dstImg);
void MatToCImage(const cv::Mat& mat, CImage& img);

void Mat2BYTE(const cv::Mat& imgSrc, std::vector<BYTE>& vecDst);

void RotatePixelImagePixel(const cv::Mat src_image, cv::Point3f* rot_axis, float rot_angle, cv::Mat& rot_img);
void RotateImage(const cv::Mat Ori, cv::Mat& Dst, int angle);
BYTE GetImgGrayAvr(const cv::Mat& src, cv::Rect& BallArea, int val);
bool FindThresholdLowerRatio(const cv::Mat& imgSrc,double ratio, BYTE* Thres);
bool FindThresholdUpperRatio(const cv::Mat& imgSrc, double ratio, BYTE* Thres);
bool FindThresholdTopRatio(cv::Mat& src, double ratio, BYTE* Thres);
bool HistogramStretch(const cv::Mat& imgSrc, cv::Mat& imgDst, int dBottomR);
bool Normalization(const cv::Mat& src, cv::Mat& dst, int value =0);
bool AdjustBrightnessByLUT(const cv::Mat& srcImage, cv::Mat& outImage, int bright, int contrast);
void SobelEdge(const cv::Mat& srcImage, cv::Mat& outImage);
bool ExtractHighRankEdge(const cv::Mat& src, std::vector<cv::Point3f>& SphereVec, std::vector<int>& GrayLev, float* comp_3x3, int Size, cv::Mat& DebugImage);

void FeatureExtraction(const cv::Mat& Ori, cv::Mat& Dst , int nOffset);
int AdjustBallBrightnessByBackground(cv::Mat& imgSrc, cv::Point center, int radius);

void PixelIntensity(const cv::Mat& srcImage);

void GatherImages(cv::Mat& dst, const  cv::Mat& src1, const  cv::Mat& src2, int mode);
void DrawBarChart(cv::Mat* img, int scaleX, int scaleY, float Data[], int numData, int maxData, int interestingIndex);
void DrawBarChart2(cv::Mat* img, int scaleX, int scaleY, float Data[], int numData, int maxData, int interestingIndex);
void DrawPointChart(cv::Mat* img, int scaleX, int scaleY, float Data1[], float Data2[], int numData, int maxData1, int maxData2, int mode);

void OnTrackbarCallback(int pos, void* userData);


void Ransac(unsigned char* source, int rows, int cols, int val);

 int SetTime(char* print_str);
 int GetTimeDur(char* print_str, BOOL bSetTime = TRUE);
 int GetTimeTotalDur(char* print_str);

#endif // UTILS_H

