#include "pch.h"
#include "Utils.h"
#include "ParameterDlg.h"
#include "ImageProcToolDlg.h"



// CParameterDlg 대화 상자

IMPLEMENT_DYNAMIC(CParameterDlg, CDialogEx)

//CParameterDlg::CParameterDlg(CWnd* pParent /*=nullptr*/)
//	: CDialogEx(IDD_PARAMETER_DIALOG, pParent)
//{
//
//}

CParameterDlg::~CParameterDlg()
{
}

void CParameterDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_SLIDER1, m_ctrlSlider);
	DDX_Control(pDX, IDC_EDIT1, m_editMinRange);
	DDX_Control(pDX, IDC_RANGE1_OK, m_btnMinOK);
	DDX_Control(pDX, IDC_EDIT2, m_editMaxRange);
	DDX_Control(pDX, IDC_RANGE2_OK, m_btnMaxOK);
	DDX_Control(pDX, IDC_EDIT3, m_editValue1);
	DDX_Control(pDX, IDC_EDIT4, m_editValue2);
}


BEGIN_MESSAGE_MAP(CParameterDlg, CDialogEx)
	ON_BN_CLICKED(IDC_APPLY, &CParameterDlg::OnBnClickedApply)
	ON_BN_CLICKED(IDC_RANGE1_OK, &CParameterDlg::OnBnClickedRange1Ok)
	ON_BN_CLICKED(IDC_RANGE2_OK, &CParameterDlg::OnBnClickedRange2Ok)
	ON_WM_CLOSE()
	ON_WM_DESTROY()
	ON_WM_NCDESTROY()
END_MESSAGE_MAP()


// CParameterDlg 메시지 처리기

BOOL CParameterDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	/*CSliderCtrl* pSlidCtrl = (CSliderCtrl*)GetDlgItem(IDC_SLIDER1);
	CMainFrame* pMain = (CMainFrame*)AfxGetApp()->m_pMainWnd;
	COpenCVPlatDoc* pDoc = (COpenCVPlatDoc*)pMain->GetActiveDocument();
	COpenCVPlatView* pView = (COpenCVPlatView*)pMain->GetActiveView();*/

	CString str = _T("");

	//최소
	m_i32SliderMin = 0;
	str.Format(_T("%d"), m_i32SliderMin);
	m_editMinRange.SetWindowText(str);
	m_btnMinOK.EnableWindow(TRUE);

	//최대
	m_i32SliderMax = 100;
	str.Format(_T("%d"), m_i32SliderMax);
	m_editMaxRange.SetWindowText(str);
	m_btnMaxOK.EnableWindow(TRUE);

	m_ctrlSlider.SetRange(m_i32SliderMin, m_i32SliderMax);

	//현재
	m_i32SliderPos = 50;
	m_ctrlSlider.SetPos(m_i32SliderPos);


	m_i32Value1 = 3;
	str.Format(_T("%d"), m_i32Value1);
	m_editValue1.SetWindowText(str);
	m_editValue1.EnableWindow(TRUE);

	m_i32Value2 = 7;
	str.Format(_T("%d"), m_i32Value2);
	m_editValue2.SetWindowText(str);
	m_editValue2.EnableWindow(TRUE);

	UpdateData(false);
	return TRUE;
}

void CParameterDlg::SetParameter(const int iMin, const bool bMin, const int iMax, const bool bMax, const int iPos, const int val1, const int val2)
{
	CString str = _T("");

	m_i32SliderMin = iMin;
	str.Format(_T("%d"), m_i32SliderMin);
	m_editMinRange.SetWindowText(str);
	m_btnMinOK.EnableWindow(bMin);

	m_i32SliderMax = iMax;
	str.Format(_T("%d"), m_i32SliderMax);
	m_editMaxRange.SetWindowText(str);
	m_btnMaxOK.EnableWindow(bMax);

	m_i32SliderPos = iPos;
	m_ctrlSlider.SetPos(m_i32SliderPos);

	m_i32Value1 = val1;
	str.Format(_T("%d"), m_i32Value1);
	m_editValue1.SetWindowText(str);

	m_i32Value2 = val2;
	str.Format(_T("%d"), m_i32Value2);
	m_editValue2.SetWindowText(str);
}

void CParameterDlg::SetPopupIndex(const int idx)
{
	m_i32Index = idx;
	TRACE("[CParameterDlg::SetPopupIndex] m_i32Index = %d\n", m_i32Index);
}


void CParameterDlg::OnBnClickedApply()
{
	if (m_i32Index == -1) 
	{
		AfxMessageBox(_T("CParameterDlg::OnBnClickedApply() m_i32Index is -1."));
		return;
	}

	CWnd* pParent = GetParent();
	if (pParent && ::IsWindow(pParent->GetSafeHwnd()))
	{
		auto* pMain = dynamic_cast<class CImageProcToolDlg*>(pParent);
		if (pMain)
		{	
			//pMain->OnApplyArithmetic(1, 1);

			CImage* img = pMain->GetImagePopupDlg(m_i32Index)->GetImage();
			cv::Mat frame = CImageToMat(*img,1);

			HistogramStretch(frame, frame, m_i32SliderPos);

			CImage out;
			MatToCImage(frame, *img);
			(*img).Save(L"blur.bmp");
			pMain->GetImagePopupDlg(m_i32Index)->ShowWindow(SW_SHOW);
			pMain->GetImagePopupDlg(m_i32Index)->SetFocus();
		}
	}

	/*CSliderCtrl* pSlidCtrl = (CSliderCtrl*)GetDlgItem(IDC_SLIDER1);
	CMainFrame* pMain = (CMainFrame*)AfxGetApp()->m_pMainWnd;
	COpenCVPlatDoc* pDoc = (COpenCVPlatDoc*)pMain->GetActiveDocument();
	COpenCVPlatView* pView = (COpenCVPlatView*)pMain->GetActiveView();*/

}


void CParameterDlg::OnBnClickedRange1Ok()
{
	CString strMinRange;
	m_editMinRange.GetWindowText(strMinRange);
	int tmp = _ttoi(strMinRange);
	if (tmp != m_i32SliderMin)
	{
		m_i32SliderMin = tmp;
		m_ctrlSlider.SetRange(m_i32SliderMin, m_i32SliderMax);
		m_i32SliderPos = (m_i32SliderPos < m_i32SliderMin) ? m_i32SliderMin : m_i32SliderPos;
	}
}


void CParameterDlg::OnBnClickedRange2Ok()
{
	CString strMaxRange;
	m_editMaxRange.GetWindowText(strMaxRange);
	int tmp = _ttoi(strMaxRange);
	if (tmp != m_i32SliderMax)
	{
		m_i32SliderMax = tmp;
		m_ctrlSlider.SetRange(m_i32SliderMin, m_i32SliderMax);
		m_i32SliderPos = (m_i32SliderPos > m_i32SliderMax)? m_i32SliderMax: m_i32SliderPos;
	}
}


void CParameterDlg::OnClose()
{
	m_i32Index = -1;
	m_i32SliderMax = 100;
	m_i32SliderMin = 0;
	m_i32SliderPos = 50;
	m_i32Value1 = 3;
	m_i32Value2 = 7;

	CDialogEx::OnClose();
}


void CParameterDlg::OnDestroy()
{
	CDialogEx::OnDestroy();

	m_i32Index = -1;
	/*CWnd* pParent = GetParent();
	if (pParent && ::IsWindow(pParent->GetSafeHwnd()))
	{
		auto* pMain = dynamic_cast<class CImageProcToolDlg*>(pParent);
		if (pMain)
		{
			pMain->RemoveParameterDlg();

		}
	}*/
}


void CParameterDlg::OnNcDestroy()
{
	CDialogEx::OnNcDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}


BOOL CParameterDlg::DestroyWindow()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.

	return CDialogEx::DestroyWindow();
}


void CParameterDlg::PostNcDestroy()
{
	CDialogEx::PostNcDestroy();

	delete this;   // modeless dialog는 스스로 소멸
}
