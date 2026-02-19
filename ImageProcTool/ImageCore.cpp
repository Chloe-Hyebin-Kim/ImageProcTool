#include "pch.h"
#include "ImageCore.h"

CImageCore* CImageCore::m_selfInstance = NULL;

CImageCore::FuncPtr CImageCore::m_pFunc = nullptr;
int CImageCore::m_i32FuncMode = 0;

CImageCore::CImageCore(void) 
{
	TRACE(_T("CImageCore::CImageCore() \n"));
}

CImageCore::~CImageCore(void)
{
	TRACE(_T("CImageCore::~CImageCore() \n"));

	// memfn 저장 공간 해제
	Clear();
	/*
	if (m_mFuncPtr) 
	{
		free(m_mFuncPtr);
		TRACE(_T("CImageCore::~CImageCore()   ***** [free(m_mFuncPtr)] ***** \n"));
	}
	*/

	for (CGzImage it : m_ImgBOT)
	{
		it.Empty();
	}

	for (CGzImage it : m_ImgTOP)
	{
		it.Empty();
	}

}

// 등록 해제
void CImageCore::Clear()
{
//멤버함수 포인터 해제
	m_objParam1 = nullptr;
	m_InvokerFunc = nullptr;
	if (m_mFuncPtr)
	{
		free(m_mFuncPtr);
		m_mFuncPtr = nullptr;
	}
	m_InvokerFunc = 0;
	m_mFuncSize = 0;

	if (m_pUserData) free(m_pUserData);
}

void CImageCore::SetFunc(FuncPtr pFun)
{
	m_pFunc = pFun;
}

bool CImageCore::RunFuncPtr(const cv::Mat& src, cv::Mat& dst, int value)
{
	if (!m_pFunc) 
		return FALSE;

	bool rst = m_pFunc(src, dst, value);

	//cv::imshow("RunFuncPtr", dst);
	//cv::waitKey(0);
	//cv::destroyWindow("RunFuncPtr");
	
	return rst;

	//사용
	//BOOL Utils_Add(const cv::Mat& src, cv::Mat& dst);
	//BOOL Utils_Sub(const cv::Mat& src, cv::Mat& dst);
	//FuncPtr fp = nullptr;
	//if (m_i32FuncMode == 0) {
	//	fp = &Utils_Add; // 함수 주소 등록
	//}
	//else {
	//	fp = &Utils_Sub; // 함수 주소 등록
	//}
	//fp(src, dst);// 호출
}
