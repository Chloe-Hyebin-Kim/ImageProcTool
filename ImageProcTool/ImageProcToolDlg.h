
// ImageProcToolDlg.h: 헤더 파일
//

#pragma once


#include "ChloeDefine.h"

struct ImageData
{
	//CPoint sImgPos;  // 이미지 좌상단 위치
	//CImage sImage;
	cv::Mat sMatImage;
	CString sImageFullPath;
	CString sImageFileName;
};

// CImageProcToolDlg 대화 상자
class CImageProcToolDlg : public CDialogEx
{
// 생성입니다.
public:
	CImageProcToolDlg(CWnd* pParent = nullptr);	// 표준 생성자입니다.
	virtual ~CImageProcToolDlg();

public:
	using InvokerFp = void (*)(int value, void* user);

	void RegisterApplyCallback(InvokerFp func, void* userData)
	{
		m_InvokerFp = func;
		m_pUserData = userData;
	}
	const int& GetFuntionMode(){return m_i32Mode;};

private:
	InvokerFp m_InvokerFp = nullptr;
	void* m_pUserData = nullptr;
	int m_i32Mode = -1;
	CString m_strMode = _T("");

private:
	vector<ImageData> m_vecImageData; // 열린 팝업 데이터


private:
	void OnApplyArithmetic(eFUNCTYPE funcType, int iValue);
	void OnApplySizeSlider();

#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_IMAGEPROCTOOL_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.
	virtual BOOL OnInitDialog();

private:
	void EnableControls(bool bIsReady =false);
	void SetSizeSlider();
	RECT GetRectToClient(int i32IDD);


private:
	int m_i32FrameX; //IDC_STATIC_PIC width
	int m_i32FrameY; //IDC_STATIC_PIC height
	//int m_i32Index; //포커싱된 팝업 인덱스


	int m_i32SliderMin;
	int m_i32SliderMax;
	int m_i32SliderPos; //강도조절슬라이더의 위치값
	int m_i32Value1;
	int m_i32Value2;
	int m_i32Size = 0;; //m_MainImage의 크기(m_sliderSize의 위치)

	CString m_strSize = _T("1");
	//CString m_strPath = _T("1");

protected:
	CRect m_MainImgRect; //IDC_STATIC_PIC 
	CImage m_MainImage;
	CPoint m_ImgPos; // m_MainImage 원하는 좌상단 위치
	cv::Mat m_MatImage;

	//CMenu* m_pMenu;
	CMenu m_Menu;
	HICON m_hIcon;
	CSliderCtrl m_sliderSize; //IDC_SLIDER1
	CMFCMenuButton m_MenuArithmetic; //IDC_MFCMENUBUTTON1
	CMFCMenuButton m_MemuAdjust; //IDC_MFCMENUBUTTON2
	CMFCMenuButton m_MemuEdgeDetect; //IDC_MFCMENUBUTTON2
	//CSliderCtrl m_ctrlSlider;	//IDC_SLIDER2 // 강도조절 슬라이더


protected:
	// 생성된 메시지 맵 함수
	DECLARE_MESSAGE_MAP()
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	//afx_msg void OnClose();
	afx_msg HCURSOR OnQueryDragIcon();

public:
	afx_msg void OnBnClickedOpenFile();
	afx_msg void OnBnClickedButton2();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnButtonMenuArithmetic();

	afx_msg void OnBnClickedHistogramstretch();
	afx_msg void OnBnClickedRange1Ok();
	afx_msg void OnBnClickedRange2Ok();


	afx_msg void OnBnClickedValue1Ok();
	afx_msg void OnBnClickedValue2Ok();

	afx_msg void OnBnClickedAdjust();
	afx_msg void OnBnClickedEdgeDetect();
};
