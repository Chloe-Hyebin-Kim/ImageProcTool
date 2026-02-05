#pragma once


#include "ImageProcTool.h"

class CImageProcToolDlg;

class CImagePopupDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CImagePopupDlg)

public:
	//CImagePopupDlg(CWnd* pParent = nullptr);
	CImagePopupDlg(const CString& path, const CString& name, const int idx, CWnd* pParent = nullptr) : CDialogEx(IDD_IMAGE_POPUP_DIALOG, pParent), m_ImgPath(path), m_ImgName(name), m_i32Index (idx) {}

	virtual ~CImagePopupDlg();
	//WM_CLOSE -> DestroyWindow -> WM_DESTROY -> WM_NCDESTROY -> PostNcDestroy


	CImage* GetImage() {return &m_Image;};


#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_IMAGE_POPUP_DIALOG };
#endif


private:
	CPoint m_ImgPos;   // 원하는 좌상단 위치
	CString m_ImgPath; // 이미지 파일 경로
	CString m_ImgName; // 이미지 파일 이름
	CImage m_Image;    // 로드된 이미지
	int m_i32Index; //몇번째 팝업창인지

protected:
	virtual void DoDataExchange(CDataExchange* pDX) override;    // DDX/DDV 지원입니다.
	virtual BOOL OnInitDialog() override;
	virtual void PostNcDestroy() override;    // modeless: 스스로 delete
	virtual void OnOK() override { DestroyWindow(); }     // <-- base 호출 금지
	virtual void OnCancel() override { DestroyWindow(); } // <-- base 호출 금지

	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg void OnClose();
	afx_msg void OnDestroy();        // X로 닫힐 때 부모에 알림

	DECLARE_MESSAGE_MAP()
};