#pragma once

#include "ImageProcTool.h"

class CParameterDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CParameterDlg)

public:
	CParameterDlg(const int idx, const int iMin, const int iMax, const int iPos, const int val1, const int val2, CWnd* pParent = nullptr) : CDialogEx(IDD_PARAMETER_DIALOG, pParent), m_i32Index(idx), m_i32SliderMin(iMin), m_i32SliderMax(iMax), m_i32SliderPos(iPos), m_i32Value1(val1), m_i32Value2(val2) {}
	//CParameterDlg(CWnd* pParent = nullptr);   // 표준 생성자입니다.
	virtual ~CParameterDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_PARAMETER_DIALOG };
#endif

private:

	int m_i32Index; //포커싱된 팝업 인덱스
	int m_i32SliderMin; 
	int m_i32SliderMax; 
	int m_i32SliderPos; //현재슬라이더값
	int m_i32Value1;
	int m_i32Value2;

protected:
	CSliderCtrl m_ctrlSlider;	// 강도조절 슬라이더
	CEdit m_editMinRange;		// 최소범위값
	CButton m_btnMinOK;			// 최소범위값 적용버튼
	CEdit m_editMaxRange;		// 최대 범위값
	CButton m_btnMaxOK;			// 최대범위값 적용버튼
	CEdit m_editValue1;			// 설정값 1
	CEdit m_editValue2;			// 설정값 2

protected:
	virtual BOOL OnInitDialog();
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	void SetParameter(const int iMin, const bool bMin, const int iMax, const bool bMax, const int iPos, const int val1, const int val2);
	void SetPopupIndex(const int idx);
	afx_msg void OnBnClickedApply();
	afx_msg void OnBnClickedRange1Ok();
	afx_msg void OnBnClickedRange2Ok();
	afx_msg void OnClose();
	afx_msg void OnDestroy();
	afx_msg void OnNcDestroy();
	virtual BOOL DestroyWindow();
	virtual void PostNcDestroy();
};
