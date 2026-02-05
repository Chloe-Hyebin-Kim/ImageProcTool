#include "pch.h"
#include "ImagePopupDlg.h"
#include "ChloeDefine.h"
#include "ImageProcToolDlg.h"

IMPLEMENT_DYNAMIC(CImagePopupDlg, CDialogEx)

BEGIN_MESSAGE_MAP(CImagePopupDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()

	ON_WM_DESTROY()
	ON_WM_CLOSE()
END_MESSAGE_MAP()

CImagePopupDlg::~CImagePopupDlg()
{
}

void CImagePopupDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BOOL CImagePopupDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 작업 표시줄에 아이콘 숨기고(툴윈도우), 항상 위는 사용자가 선택
	//ModifyStyleEx(0, WS_EX_TOOLWINDOW);

	if (!m_ImgPath.IsEmpty())
	{
		HRESULT hr = m_Image.Load(m_ImgPath);
		if (FAILED(hr) || m_Image.IsNull())
		{
			AfxMessageBox(_T("이미지 로드 실패: ") + m_ImgPath);
			PostMessage(WM_CLOSE);
			return TRUE;
		}
		else //if (SUCCEEDED(hr))
		{
			int imgWidth = m_Image.GetWidth();
			int imgHeight = m_Image.GetHeight();

			// 팝업 창 크기를 이미지에 맞춤(여유 여백 포함)
			CRect rect;
			GetClientRect(&rect);

			const int margin = 40;//여유 여백 +40
			if (imgWidth > rect.Width())
			{
				m_ImgPos.x = rect.left;
				rect.SetRect(CPoint(rect.left, rect.top), CPoint(rect.left + imgWidth + margin, rect.bottom));
			}

			if (imgHeight > rect.Height())
			{
				m_ImgPos.y = rect.top;
				rect.SetRect(CPoint(rect.left, rect.top), CPoint(rect.right, rect.top + imgHeight + margin));
			}

			m_ImgPos = CPoint(rect.CenterPoint().x - (imgWidth * HALF), rect.CenterPoint().y - (imgHeight * HALF));


			AdjustWindowRectEx(&rect, GetStyle(), FALSE, GetExStyle());
			SetWindowPos(nullptr, 0, 0, rect.Width(), rect.Height(), SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);

			SetWindowText(m_ImgName); // 타이틀에 파일명

			//SetDlgItemText((IDC_TEXT_IMG_TITLE), m_ImgPath);//파일경로
			ShowWindow(SW_SHOWNOACTIVATE);


			return TRUE;

		}
	}
	return TRUE;
}

void CImagePopupDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		//CAboutDlg dlgAbout;
		//dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

void CImagePopupDlg::OnPaint()
{
	CPaintDC dc(this);

	if (!m_Image.IsNull())
	{
		m_Image.Draw(dc.m_hDC, m_ImgPos.x, m_ImgPos.y);
	}

	// 기본 OnPaint 처리
	CDialogEx::OnPaint();
}

void CImagePopupDlg::OnClose()
{ 
	// Destroy 하지 말고 그냥 닫기만
	CDialogEx::OnClose();
}

void CImagePopupDlg::OnDestroy()
{
	// 이후 CImage 리소스 정리
	if (!m_Image.IsNull())
		m_Image.Destroy();
		
	// 부모에게 자기 포인터 제거 요청 우선
	CWnd* pParent = GetParent();
	if (pParent && ::IsWindow(pParent->GetSafeHwnd()))
	{
		auto* pMain = dynamic_cast<class CImageProcToolDlg*>(pParent);
		if (pMain)
			pMain->RemovePopup(this, m_i32Index);
	}

	CDialogEx::OnDestroy();
}

void CImagePopupDlg::PostNcDestroy()
{
	CDialogEx::PostNcDestroy();

	delete this;   // modeless dialog는 스스로 소멸
}