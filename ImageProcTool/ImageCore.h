#pragma once


#include "ChloeDefine.h"
#include "GzImage.h"//..\..\ImageProcTool\ImageProcTool\

#define GETCORE() CImageCore::GetInstance()
#define ASSERTCORE(pCore)	if (!pCore){ MSG_ERROR(_T("FATAL ERROR: GETCORE() returns NULL")); return false;}

class CImageCore
{
/* ++++++++++++++++++++++++++++++++++ 멤버함수 포인터를 바이트로 저장 및 호출 ++++++++++++++++++++++++++++++++++ */


public:
	// 내부에서 통일된 호출기 타입
	using InvokerMemberFuntion = BOOL(*)(void* obj, void* memfnBytes, const cv::Mat& src, cv::Mat& dst, int i32Param);
	
	// T 클래스의 "BOOL (T::*)(const Mat&, Mat&, int)" 멤버함수 등록
	template<typename T>
	void SetCallbackParam1Func(T* obj, BOOL(T::* memfn)(const cv::Mat&, cv::Mat&, int))
	{
		// 1) 객체 저장
		m_objParam1 = obj;

		// 2) 멤버 함수 포인터는 크기가 컴파일러/상속구조에 따라 다르기 때문에 raw bytes로 저장
		const size_t sz = sizeof(memfn);
		if (m_mFuncPtr) free(m_mFuncPtr);
		m_mFuncPtr = malloc(sz);
		m_mFuncSize = sz;

		std::memcpy(m_mFuncPtr, &memfn, sz);

		// 3) 타입별 호출기 지정 (T 타입에 맞는 호출기)
		m_InvokerFunc = &InvokeMemberFuntion<T>;
	}


	// 호출
	BOOL CallbackFunc(const cv::Mat& src, cv::Mat& dst, int i32Param)
	{
		if (!m_objParam1 || !m_InvokerFunc || !m_mFuncPtr) return FALSE;
		return m_InvokerFunc(m_objParam1, m_mFuncPtr, src, dst, i32Param);
	}

private:

	// //(EX) //   BOOL Utils_BallImageNormalization(const cv::Mat& src, cv::Mat& dst) //->#include "Utils.h"
	void* m_objParam1 = nullptr;	// 실제 객체(this)
	void* m_mFuncPtr = nullptr;	// 멤버함수 포인터를 저장할 공간(바이트)
	size_t  m_mFuncSize = 0;	// 저장 크기(컴파일러/상속구조에 따라 포인터는 크기가 고정이 아니어서 raw bytes로 저장)
	InvokerMemberFuntion m_InvokerFunc = nullptr;  // Wrapper 함수

	template<typename T>
	static BOOL InvokeMemberFuntion(void* obj, void* memfnBytes, const cv::Mat& src, cv::Mat& dst, int i32Param)
	{
		// 바이트에서 멤버함수 포인터 복원
		BOOL(T:: * memfn)(const cv::Mat&, cv::Mat&, int);
		std::memcpy(&memfn, memfnBytes, sizeof(memfn));

		// 멤버함수 호출.호출은 (obj->*memfn)(매개변수) 형태
		return (static_cast<T*>(obj)->*memfn)(src, dst, i32Param);
	}



	////사용 예
	////ClassA a;
	////CDimpleMatching dm;

	//// 멤버함수 등록 (wrapper 없음)
	//GETCORE()->SetCallbackParam1Func(&Utils, &Utils::funtionParam1);

	//cv::Mat src = cv::Mat::zeros(100, 100, CV_8UC1);
	//cv::Mat dst;
	//int param1 = 10;
	//BOOL ok = GETCORE()->CallbackFunc(src, dst, param1);

	//// 필요 시 해제
	//GETCORE()->Clear();


/* ---------------------------------- 멤버함수 포인터를 바이트로 저장 및 호출 ---------------------------------- */























/* ++++++++++++++++++++++++++++++++++ 전역 Utils 함수를 일반 함수포인터로 저장 및 호출 ++++++++++++++++++++++++++++++++++ */

public:
	using InvokerFuncPtr = void (*)(int value, void* user);

	void RegisterFuncPtrCallback(InvokerFuncPtr func, void* userData)
	{
		m_InvokerFp = func;
		m_pUserData = userData;
	}

	InvokerFuncPtr GetInvokerFp(){return m_InvokerFp;};

private:
	InvokerFuncPtr m_InvokerFp = nullptr;
	void* m_pUserData = nullptr;



public:
	using FuncPtr = bool(*)(const cv::Mat&, cv::Mat&, int );//함수포인터 타입 정의
	FuncPtr GetFuncPtr() { return m_pFunc; };
	static void SetFunc(FuncPtr pFun);
	static bool RunFuncPtr(const cv::Mat& src, cv::Mat& dst, int value);

private:
	static FuncPtr m_pFunc;// = nullptr;
	static int m_i32FuncMode;// = 0;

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



/* ---------------------------------- 전역 Utils 함수를 일반 함수포인터로 저장 및 호출 ---------------------------------- */




private:
	static CImageCore* m_selfInstance;

	CGzImage m_ImgTOP[4];
	CGzImage m_ImgBOT[4];
	CGzImage m_CamImages[4][GZ_CAMERA_MAX];

private:
	CImageCore(void);

	void Clear();	// 함수 포인터 등록 해제

public:
	~CImageCore(void);
	static CImageCore* CreateInstance()
	{
		if (m_selfInstance == NULL)
		{
			m_selfInstance = new CImageCore;
		}
		return m_selfInstance;
	};

	static CImageCore* GetInstance()
	{
		return m_selfInstance;
	}

	static void Release()
	{
		if (m_selfInstance != NULL)
		{
			delete m_selfInstance;
			m_selfInstance = NULL;
		}
	};

	CGzImage* GetTopImgSet() { return m_ImgTOP; };
	CGzImage* GetBotImgSet() { return m_ImgBOT; };
};
