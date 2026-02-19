
// ImageProcToolDlg.cpp: 구현 파일
//

#include "pch.h"
#include "ImageProcTool.h"
#include "ImageProcToolDlg.h"

#include "ImageCore.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


static CImageCore* g_pCore = NULL;

// 응용 프로그램 정보에 사용되는 CAboutDlg 대화 상자입니다.

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

// 구현입니다.
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CImageProcToolDlg 대화 상자



CImageProcToolDlg::CImageProcToolDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_IMAGEPROCTOOL_DIALOG, pParent)
	, m_strSize(_T(""))
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);

}

void CImageProcToolDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_SLIDER1, m_sliderSize);
	DDX_Control(pDX, IDC_MFCMENUBUTTON1, m_MenuArithmetic);
	DDX_Control(pDX, IDC_MFCMENUBUTTON2, m_MemuAdjust);
	DDX_Control(pDX, IDC_MFCMENUBUTTON3, m_MemuEdgeDetect);
}

BEGIN_MESSAGE_MAP(CImageProcToolDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_BNT_OPENFILE, &CImageProcToolDlg::OnBnClickedOpenFile)
	ON_BN_CLICKED(IDC_BUTTON2, &CImageProcToolDlg::OnBnClickedButton2)

	ON_BN_CLICKED(IDC_MFCMENUBUTTON1, OnButtonMenuArithmetic)
	ON_BN_CLICKED(IDC_MFCMENUBUTTON2, &CImageProcToolDlg::OnBnClickedAdjust)
	ON_BN_CLICKED(IDC_MFCMENUBUTTON3, &CImageProcToolDlg::OnBnClickedAdjust)

	ON_BN_CLICKED(IDC_HISTO_STRETCH, &CImageProcToolDlg::OnBnClickedHistogramstretch)
	ON_BN_CLICKED(IDC_RANGE1_OK, &CImageProcToolDlg::OnBnClickedRange1Ok)
	ON_BN_CLICKED(IDC_RANGE2_OK, &CImageProcToolDlg::OnBnClickedRange2Ok)

	ON_BN_CLICKED(IDC_VALUE1_OK, &CImageProcToolDlg::OnBnClickedValue1Ok)
	ON_BN_CLICKED(IDC_VALUE2_OK, &CImageProcToolDlg::OnBnClickedValue2Ok)

	ON_WM_HSCROLL()

	//ON_WM_CLOSE()
END_MESSAGE_MAP()

CImageProcToolDlg::~CImageProcToolDlg()
{
	if (g_pCore)
	{
		delete g_pCore;
		g_pCore = NULL;
	}
}

RECT CImageProcToolDlg::GetRectToClient(int i32IDD)
{
	RECT rc1; //상하좌우 테두리와 상단 타이틀 크기를 포함한 윈도우 상에서의 좌표
	RECT rc1_c;// 대화상자의 클라이언트 영역을 로컬좌표 사용한 i32IDD의 좌표

	HWND hwndItem = ::GetDlgItem(this->m_hWnd, i32IDD);// 대화상자의 윈도우 핸들러
	::GetWindowRect(hwndItem, &rc1); //상하좌우 테두리와 상단 타이틀 크기를 포함한 윈도우 상에서의 좌표
	
	POINT rc1LT = { rc1.left, rc1.top };
	POINT rc1RB = { rc1.right, rc1.bottom };
	::ScreenToClient(m_hWnd, &rc1LT);
	::ScreenToClient(m_hWnd, &rc1RB);

	rc1_c = { rc1LT.x, rc1LT.y, rc1RB.x, rc1RB.y };// 대화상자의 클라이언트 영역을 로컬좌표 사용한 i32IDD의 좌표
	return rc1_c;
}


// CImageProcToolDlg 메시지 처리기

BOOL CImageProcToolDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 시스템 메뉴에 "정보..." 메뉴 항목을 추가합니다.

	// IDM_ABOUTBOX는 시스템 명령 범위에 있어야 합니다.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 이 대화 상자의 아이콘을 설정합니다.  응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	//  프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	// TODO: 여기에 추가 초기화 작업을 추가합니다.


	g_pCore = CImageCore::CreateInstance();

	//메뉴
	m_Menu.LoadMenu(IDR_MENU1);
	//((CMFCMenuButton*)GetDlgItem(IDC_MFCMENUBUTTON1))->m_hMenu = m_Menu.GetSubMenu(0)->GetSafeHmenu();
	m_MenuArithmetic.m_hMenu = m_Menu.GetSubMenu(0)->GetSafeHmenu();
	m_MenuArithmetic.SizeToContent();
	m_MenuArithmetic.m_bOSMenu = FALSE;
	m_MenuArithmetic.m_bDefaultClick = FALSE;


	m_MemuAdjust.m_hMenu = m_Menu.GetSubMenu(1)->GetSafeHmenu();
	m_MemuAdjust.SizeToContent();
	m_MemuAdjust.m_bOSMenu = FALSE;
	m_MemuAdjust.m_bDefaultClick = FALSE;

	m_MemuEdgeDetect.m_hMenu = m_Menu.GetSubMenu(1)->GetSafeHmenu();
	m_MemuEdgeDetect.SizeToContent();
	m_MemuEdgeDetect.m_bOSMenu = FALSE;
	m_MemuEdgeDetect.m_bDefaultClick = FALSE;


	//IDC_STATIC_PIC프레임
	GetDlgItem(IDC_STATIC_PIC)->GetClientRect(&m_MainImgRect);
	m_i32FrameX = m_MainImgRect.Width();
	m_i32FrameY = m_MainImgRect.Height();

	//사이즈 조절 슬라이더
	m_sliderSize.SetRange(-4, 4);	// 슬라이더 컨트롤의 최소/최대값 설정
	m_sliderSize.SetPos(0);			// 슬라이더 컨트롤의 위치 설정
	m_sliderSize.SetTicFreq(1);		// 눈금 간격 설정, 속성의 눈금과 자동 눈금이 True 설정 시
	m_sliderSize.SetLineSize(1);	// 키보드 방향키로 움직였을 때의 간격 설정
	m_i32Size = 0;
	m_strSize = _T("원본");
	GetDlgItem(IDC_STATIC_SIZE)->SetWindowText(m_strSize);


	CString str = _T("");

	//최소
	m_i32SliderMin = 0;
	str.Format(_T("%d"), m_i32SliderMin);
	GetDlgItem(IDC_EDIT1)->SetWindowText(str);
	GetDlgItem(IDC_RANGE1_OK)->EnableWindow(TRUE);

	//최대
	m_i32SliderMax = 100;
	str.Format(_T("%d"), m_i32SliderMax);
	GetDlgItem(IDC_EDIT2)->SetWindowText(str);
	GetDlgItem(IDC_RANGE2_OK)->EnableWindow(TRUE);
	((CSliderCtrl*)GetDlgItem(IDC_SLIDER2))->SetRange(m_i32SliderMin, m_i32SliderMax);

	//현재
	m_i32SliderPos = 50;
	((CSliderCtrl*)GetDlgItem(IDC_SLIDER2))->SetPos(m_i32SliderPos);
	((CSliderCtrl*)GetDlgItem(IDC_SLIDER2))->SetTicFreq(1);
	((CSliderCtrl*)GetDlgItem(IDC_SLIDER2))->SetLineSize(1);


	m_i32Value1 = 3;
	str.Format(_T("%d"), m_i32Value1);
	GetDlgItem(IDC_EDIT3)->SetWindowText(str);
	GetDlgItem(IDC_EDIT3)->EnableWindow(TRUE);

	m_i32Value2 = 7;
	str.Format(_T("%d"), m_i32Value2);
	GetDlgItem(IDC_EDIT4)->SetWindowText(str);
	GetDlgItem(IDC_EDIT4)->EnableWindow(TRUE);

	EnableControls();

	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

void CImageProcToolDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면
//  아래 코드가 필요합니다.  문서/뷰 모델을 사용하는 MFC 애플리케이션의 경우에는
//  프레임워크에서 이 작업을 자동으로 수행합니다.

void CImageProcToolDlg::OnPaint()
{

	CPaintDC dc(this);


	if (!m_MainImage.IsNull())
	{
		m_MainImage.Draw(dc.GetSafeHdc(),m_MainImgRect);//m_MainImgRect 꽉차게 m_MainImage를 조절
		//m_MainImage.Draw(dc.GetSafeHdc(), m_ImgPos.x, m_ImgPos.y);
	}

	CDialogEx::OnPaint();

	//if (IsIconic())
	//{
	//	CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트입니다.
	//	SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);
	//	// 클라이언트 사각형에서 아이콘을 가운데에 맞춥니다.
	//	int cxIcon = GetSystemMetrics(SM_CXICON);
	//	int cyIcon = GetSystemMetrics(SM_CYICON);
	//	CRect rect;
	//	GetClientRect(&rect);
	//	int x = (rect.Width() - cxIcon + 1) / 2;
	//	int y = (rect.Height() - cyIcon + 1) / 2;
	//	// 아이콘을 그립니다.
	//	dc.DrawIcon(x, y, m_hIcon);
	//}
	//else
	//{
	//	CDialogEx::OnPaint();
	//}
}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다.
HCURSOR CImageProcToolDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


void CImageProcToolDlg::EnableControls(bool bIsReady /*=false*/)
{
	bool bImage = !m_MainImage.IsNull();

	((CSliderCtrl*)GetDlgItem(IDC_SLIDER1))->EnableWindow(bImage);
	((CSliderCtrl*)GetDlgItem(IDC_SLIDER2))->EnableWindow(bImage);
	m_MenuArithmetic.EnableWindow(bImage);
	GetDlgItem(IDC_EDIT1)->EnableWindow(bImage);
	GetDlgItem(IDC_EDIT2)->EnableWindow(bImage);
	GetDlgItem(IDC_RANGE1_OK)->EnableWindow(bImage);
	GetDlgItem(IDC_RANGE2_OK)->EnableWindow(bImage);
	GetDlgItem(IDC_EDIT3)->EnableWindow(bImage);
	GetDlgItem(IDC_EDIT4)->EnableWindow(bImage);
	GetDlgItem(IDC_VALUE1_OK)->EnableWindow(bImage);
	GetDlgItem(IDC_VALUE2_OK)->EnableWindow(bImage);

}

void CImageProcToolDlg::OnBnClickedOpenFile()
{
	if (!m_MainImage.IsNull())
	{
		m_MainImage.Destroy(); // 기존 이미지 해제
	}

	static TCHAR BASED_CODE szFilter[] = _T("Image Files (*.bmp;*.jpg;*.png)|*.bmp;*.jpg;*.png|All Files (*.*)|*.*||");
	CFileDialog dlg(TRUE, _T("jpg"), NULL, OFN_FILEMUSTEXIST | OFN_ALLOWMULTISELECT, szFilter, this);

	if (dlg.DoModal() != IDOK)
		return;


	CString strPathName = dlg.GetPathName();	
	HRESULT hr = m_MainImage.Load(strPathName);

	//cv::Mat img = cv::imread(GetCStringToCvStr(strPathName), CV_8U);
	//UtilsShowImg("region_Tar", img);



//	m_strPath = strPathName;


	if (FAILED(hr) || m_MainImage.IsNull())
	{
		AfxMessageBox(_T("이미지 로드 실패"));
		return;
	}
	else
	{
		m_MatImage = CImageToMat(m_MainImage);

		CString strTmp = strPathName.Right(30);
		strPathName.Format(_T("...%s"), strTmp);
		SetDlgItemText(IDC_STATIC_FILEPATH, strTmp);

		int imgWidth = m_MainImage.GetWidth();
		int imgHeight = m_MainImage.GetHeight();
		
		RECT rectPic = GetRectToClient(IDC_STATIC_PIC);
		m_ImgPos.x= rectPic.left;
		m_ImgPos.y= rectPic.top;
		/*m_MainImgRect.SetRect(m_ImgPos, CPoint(m_ImgPos.x + imgWidth, m_ImgPos.y + imgHeight));

		if (imgWidth > m_i32FrameX)
		{
			m_MainImgRect.SetRect(m_ImgPos, CPoint(m_ImgPos.x + m_i32FrameX, m_ImgPos.y + imgHeight));
		}
		if (imgHeight > m_i32FrameY)
		{
			m_MainImgRect.SetRect(m_ImgPos, CPoint(m_ImgPos.x + imgWidth, m_ImgPos.y + m_i32FrameY));
		}*/
		float iSize = (m_i32Size < 0) ? (1.0 / (abs(m_i32Size) + 1)) : (abs(m_i32Size) + 1);
		m_MainImgRect.SetRect(m_ImgPos, CPoint((m_ImgPos.x + (imgWidth * iSize)), (m_ImgPos.y + (imgHeight * iSize))));


		if ((m_MainImgRect.right - m_MainImgRect.left) > m_i32FrameX)
		{
			m_MainImgRect.SetRect(m_ImgPos, CPoint(m_ImgPos.x + m_i32FrameX, (m_ImgPos.y + (imgHeight * iSize))));
		}
		if ((m_MainImgRect.top - m_MainImgRect.bottom) > m_i32FrameY)
		{
			m_MainImgRect.SetRect(m_ImgPos, CPoint((m_ImgPos.x + (imgWidth * iSize)), m_ImgPos.y + m_i32FrameY));
		}
		
		SetWindowText(GetFileNameFromPath(strPathName)); // 타이틀에 파일명
	}

	EnableControls();

	// 필요 시 화면 갱신
	//InvalidateRect(&m_MainImgRect, FALSE); // 특정 영역만 다시 그림
	Invalidate();  // 전체 클라이언트 영역 다시그림
	UpdateWindow(); // 즉시 화면 반영
}

void CImageProcToolDlg::OnBnClickedButton2()
{
	/*if (!m_MainImage.IsNull())
	{
		cv::Mat img = CImageToMat(m_MainImage);
		UtilsShowImg("region_Tar", img);
	}*/

	//GetTestImage(pImageSet);
	CGzImage* arrImgTOP = GETCORE()->GetTopImgSet();
	CGzImage* arrImgBOT = GETCORE()->GetBotImgSet();

	cv::Mat* pBottomImgSet[5];
	cv::Point3f bottomBallInfo[5]; //(centerX,centerY,radius)
	float f32BotTimeStamp[5];

	cv::Mat* pTopImgSet[5];
	cv::Point3f topBallInfo[5]; //(centerX,centerY,radius)
	float f32TopTimeStamp[5];

	cv::Point initialROIBallPos2D_SIDE, initialROIBallPos2D_TOP;
	int botOffset, topOffset;

	for (int i = 0; i < 5; i++)
	{
		//*pBottomImgSet[0] = cv::Mat::zeros(cv::Size(100,100), CV_8UC1);
		pBottomImgSet[i] = &cv::Mat();
		pTopImgSet[i] = &cv::Mat();
	}

	FILE* fp = nullptr;
	errno_t err = fopen_s(&fp, "TestPathIMG.csv", "r");//FILE* fp = fopen("testPath.csv", "r");
	if (err == 0 && fp)
	{
		fscanf(fp, "%d,%d,%d,%d,%d,%d", &(initialROIBallPos2D_SIDE.x), &(initialROIBallPos2D_SIDE.y), &botOffset, &(initialROIBallPos2D_TOP.x), &(initialROIBallPos2D_TOP.y), &topOffset);

		//cv::Rect roi;
		int xMin = MAXINT;
		int xMax = 0;

		char cPath[MAXSTRSIZE]; //(%511[^,\r\n], (unsigned)_countof(cPath) ) : 511 = MAXSTRSIZE-1 (\0 NULL 고려)
		for (int i = 0; i < 4; i++)
		{
			/********** Bottom :ORIGIN_IDX **********/
			int nread = fscanf_s(fp, "%f,%f,%f,%f,%511[^,\r\n]", &(bottomBallInfo[i].x), &(bottomBallInfo[i].y), &(bottomBallInfo[i].z), &(f32BotTimeStamp[i]), cPath, (unsigned)_countof(cPath));//ballCenterPos, ballRadius , timestamp, 
			//int nread = fscanf_s(fp, "%511[^,\r\n]", cPath, (unsigned)_countof(cPath));
			cv::Mat tmpSrc = cv::imread(cPath, CV_8U);
			//arrImgBOT[i].m_Image = cv::imread(cPath, CV_8U);
			tmpSrc.copyTo(*pBottomImgSet[i]);

			xMin = _min(xMin, bottomBallInfo[i].x - MAXBALLRADIUS);
			xMax = _max(xMax, bottomBallInfo[i].x + MAXBALLRADIUS);

			/********** Top :ORIGIN_IDX **********/
			nread = fscanf_s(fp, "%f,%f,%f,%f,%511[^,\r\n]", &(topBallInfo[i].x), &(topBallInfo[i].y), &(topBallInfo[i].z), &(f32TopTimeStamp[i]), cPath, (unsigned)_countof(cPath));//ballCenterPos, ballRadius , timestamp, 
			//int nread = fscanf_s(fp, "%511[^,\r\n]", cPath, (unsigned)_countof(cPath));
			tmpSrc = cv::imread(cPath, CV_8U);
			//arrImgTOP[i].m_Image = cv::imread(cPath, CV_8U);
			tmpSrc.copyTo(*pTopImgSet[i]);
			
			
			//cv::circle(*pBottomImgSet[i], cv::Point((int)bottomBallInfo[i].x, (int)bottomBallInfo[i].y), bottomBallInfo[i].z + 5, 0, -1);
			//cv::circle(*pTopImgSet[i], cv::Point((int)topBallInfo[i].x, (int)topBallInfo[i].y), topBallInfo[i].z + 5, 0, -1);
			//UtilsShowImg("bottom", *pBottomImgSet[i]);
			//UtilsShowImg("top", *pTopImgSet[i]);
			

			xMin = _min(xMin, topBallInfo[i].x - MAXBALLRADIUS);
			xMax = _max(xMax, topBallInfo[i].x + MAXBALLRADIUS);
		}

		if (xMin < 0)
			xMin = 0;
		if (xMax > TRAJ_IMAGE_WIDTH)
			xMax = TRAJ_IMAGE_WIDTH;


		cv::Rect roi = cv::Rect(cv::Point(xMin, 0), cv::Point(xMax, TRAJ_IMAGE_HEIGHT)); //클럽box ROI

		for (int i = 0; i < 4; i++)
		{
			arrImgBOT[i].start_x = xMin; //TRAJ_IMAGE_WIDTH의 길이를 가진 원본이미지를 자를때 그 시작점
			arrImgBOT[i].start_y = 0;
			arrImgBOT[i].width = xMax - xMin;//roi.width
			arrImgBOT[i].height = roi.height;
			arrImgBOT[i].center_x = bottomBallInfo[i].x - xMin; //원중심x 좌표
			arrImgBOT[i].center_y = bottomBallInfo[i].y;  //원중심y 좌표
			arrImgBOT[i].radius = bottomBallInfo[i].z;  //원중심y 좌표
	
			arrImgTOP[i].start_x = xMin; //TRAJ_IMAGE_WIDTH의 길이를 가진 원본이미지를 자를때 그 시작점
			arrImgTOP[i].start_y = 0;
			arrImgTOP[i].width = xMax - xMin;
			arrImgTOP[i].height = roi.height;
			arrImgTOP[i].center_x = topBallInfo[i].x - xMin; //원중심x 좌표
			arrImgTOP[i].center_y = topBallInfo[i].y; //원중심y 좌표
			arrImgTOP[i].radius = topBallInfo[i].z; //원중심y 좌표

			(&(*pBottomImgSet[i])(roi))->copyTo(arrImgBOT[i].m_Image); //bot 클럽 roi 만 복사
			(&(*pTopImgSet[i])(roi))->copyTo(arrImgTOP[i].m_Image); //top 클럽 roi 만 복사
			//UtilsShowImg("top", arrImgTOP[i].m_Image);
			//int nOutSideAvr_bot = AdjustBallBrightnessByBackground(arrImgBOT[i].m_Image, cv::Point(arrImgBOT[i].center_x, arrImgBOT[i].center_y), arrImgBOT[i].radius);
			//int nOutSideAvr_top = AdjustBallBrightnessByBackground(arrImgTOP[i].m_Image, cv::Point(arrImgTOP[i].center_x, arrImgTOP[i].center_y), arrImgTOP[i].radius);
			cv::circle(arrImgBOT[i].m_Image, cv::Point((int)arrImgBOT[i].center_x, (int)arrImgBOT[i].center_y), arrImgBOT[i].radius + 5, 0, -1);
			cv::circle(arrImgTOP[i].m_Image, cv::Point((int)arrImgTOP[i].center_x, (int)arrImgTOP[i].center_y), arrImgTOP[i].radius + 5, 0, -1);
			//cv::Mat tmpSrc;
			//UtilsShowImg_Trackbar("HistogramStretch",10,50, arrImgBOT[i].m_Image, tmpSrc);
			
			//UtilsShowImg("HistogramStretch", arrImgBOT[i].m_Image);
			//HistogramStretch(arrImgBOT[i].m_Image, arrImgBOT[i].m_Image,10);
			//HistogramStretch(arrImgTOP[i].m_Image, arrImgTOP[i].m_Image,10);
			//cv::cvtColor(arrImgBOT[i].m_Image, arrImgBOT[i].m_Image, cv::COLOR_GRAY2RGB); //컬러 전환
			//cv::cvtColor(arrImgTOP[i].m_Image, arrImgTOP[i].m_Image, cv::COLOR_GRAY2RGB); //컬러 전환
		}
	}

	fclose(fp);
	fp = nullptr;
}


void CImageProcToolDlg::SetSizeSlider()
{
	int iPos = m_sliderSize.GetPos();

	if (iPos != m_i32Size)
	{
		int iSize = iPos;
		if (0 == iPos)
		{
			m_strSize = _T("원본");
		}
		else if (0 < iPos)
		{
			m_strSize.Format(_T("%d 배"), iPos + 1);
		}
		else
		{
			m_strSize.Format(_T("1/%d 배"), (iPos * (-1)) + 1);
		}

		m_i32Size = iPos;
		GetDlgItem(IDC_STATIC_SIZE)->SetWindowText(m_strSize);
	}
}

void CImageProcToolDlg::OnApplySizeSlider()
{
	int imgWidth = m_MainImage.GetWidth();
	int imgHeight = m_MainImage.GetHeight();
	float iSize = (m_i32Size<0)? (1.0 / (abs(m_i32Size) + 1)): (abs(m_i32Size) + 1);
	m_MainImgRect.SetRect(m_ImgPos, CPoint((m_ImgPos.x + (imgWidth * iSize)), (m_ImgPos.y +(imgHeight * iSize))));


	if ((m_MainImgRect.right- m_MainImgRect.left) > m_i32FrameX)
	{
		m_MainImgRect.SetRect(m_ImgPos, CPoint(m_ImgPos.x + m_i32FrameX, (m_ImgPos.y + (imgHeight * iSize)) ));
	}
	if ((m_MainImgRect.top - m_MainImgRect.bottom) > m_i32FrameY)
	{
		m_MainImgRect.SetRect(m_ImgPos, CPoint((m_ImgPos.x + (imgWidth * iSize)), m_ImgPos.y + m_i32FrameY));
	}
}


void CImageProcToolDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	UpdateData(TRUE); // 슬라이더 값 읽기
	if (m_MainImage.IsNull())
	{
		MessageBox(_T("이미지가 없습니다."));
		return;
	}

	CSliderCtrl* pSlidCtrl = (CSliderCtrl*)pScrollBar;
	if (pSlidCtrl->GetDlgCtrlID() == IDC_SLIDER1)//(pSlidCtrl == &m_sliderSize) 
	{
		SetSizeSlider();
		OnApplySizeSlider();
	}
	else if (pSlidCtrl->GetDlgCtrlID() == IDC_SLIDER2)//(pSlidCtrl == &m_ctrlSlider)
	{
		//m_strY.Format(_T("%d"), pSlidCtrl->GetPos());
		m_i32SliderPos = pSlidCtrl->GetPos();
		CString strRange;
		strRange.Format(_T("%d"), m_i32SliderPos);
		GetDlgItem(IDC_STATIC_POS)->SetWindowText(strRange);
	
		const int value = m_i32SliderPos;

		CGzImage* arrImgTOP = GETCORE()->GetTopImgSet();
		cv::Mat tmpSrc;
		UtilsShowImg_Trackbar(m_strMode, 10, 50, arrImgTOP[0].m_Image, tmpSrc);

		//cv::Mat tmp = m_MatImage.clone();
		//cv::Mat tmpSrc;
		//if (GETCORE()->GetFuncPtr())
		//	GETCORE()->RunFuncPtr(m_MatImage, tmp, value);
	}
	
	// 슬라이더 컨트롤의 위치가 변경될 때마다 에디트 컨트롤의 텍스트를 수정한다.
	UpdateData(FALSE); // 에디트 박스 반영

	// 필요 시 화면 갱신
	//InvalidateRect(&m_MainImgRect, FALSE); // 특정 영역만 다시 그림
	Invalidate();  // 전체 클라이언트 영역 다시그림
	UpdateWindow(); // 즉시 화면 반영

	CDialogEx::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CImageProcToolDlg::OnButtonMenuArithmetic()
{
	eFUNCTYPE eCurFunc = FUNCTYPE_NONE;
	CString strItem;
	switch (m_MenuArithmetic.m_nMenuResult)
	{
	case ID_ITEM_1:
	{
		strItem = _T("Add");
		eCurFunc = ARITH_ADD;
		m_i32Mode = 1;
		m_strMode = _T("HistogramStretch");
		GETCORE()->SetFunc(&HistogramStretch);
	}	break;

	case ID_ITEM_2:
	{
		strItem = _T("Subtract");
		eCurFunc = ARITH_SUBTRACT;
	}	break;

	case ID_ITEM_3: 
	{

		strItem = _T("Difference");
		eCurFunc = ARITH_DIFFERENCE;
	}	break;

	case ID_ITEM_4:
	{
		strItem = _T("Multiply");
		eCurFunc = ARITH_MULTIPLY;

	}	break;
		
	case ID_ITEM_5:
	{
		strItem = _T("Divide");
		eCurFunc = ARITH_DIVIDE;

	}	break;

	default:
	{
		strItem = _T("Default Menu Button Action");

	}	break;
	}

	MessageBox(strItem);
}


void CImageProcToolDlg::OnBnClickedAdjust()
{
	eFUNCTYPE eCurFunc = FUNCTYPE_NONE;
	CString strItem;
	switch (m_MenuArithmetic.m_nMenuResult)
	{
	case ID_ITEM2_1:
	{
		strItem = _T("Add");
		eCurFunc = ARITH_ADD;
		m_i32Mode = 1;
		m_strMode = _T("HistogramStretch");
		GETCORE()->SetFunc(&HistogramStretch);
	}	break;

	case ID_ITEM2_2:
	{
		strItem = _T("Subtract");
		eCurFunc = ARITH_SUBTRACT;
	}	break;

	case ID_ITEM2_3:
	{

		strItem = _T("Difference");
		eCurFunc = ARITH_DIFFERENCE;
	}	break;

	case ID_ITEM2_4:
	{
		strItem = _T("Multiply");
		eCurFunc = ARITH_MULTIPLY;

	}	break;

	case ID_ITEM2_5:
	{
		strItem = _T("Divide");
		eCurFunc = ARITH_DIVIDE;

	}	break;

	default:
	{
		strItem = _T("Default Menu Button Action");

	}	break;
	}

	MessageBox(strItem);
}


void CImageProcToolDlg::OnBnClickedEdgeDetect()
{
	eFUNCTYPE eCurFunc = FUNCTYPE_NONE;
	CString strItem;
	switch (m_MenuArithmetic.m_nMenuResult)
	{
	case ID_ITEM2_1:
	{
		strItem = _T("Add");
		eCurFunc = ARITH_ADD;
		m_i32Mode = 1;
		m_strMode = _T("HistogramStretch");
		GETCORE()->SetFunc(&HistogramStretch);
	}	break;

	case ID_ITEM2_2:
	{
		strItem = _T("Subtract");
		eCurFunc = ARITH_SUBTRACT;
	}	break;

	case ID_ITEM2_3:
	{

		strItem = _T("Difference");
		eCurFunc = ARITH_DIFFERENCE;
	}	break;

	case ID_ITEM2_4:
	{
		strItem = _T("Multiply");
		eCurFunc = ARITH_MULTIPLY;

	}	break;

	case ID_ITEM2_5:
	{
		strItem = _T("Divide");
		eCurFunc = ARITH_DIVIDE;

	}	break;

	default:
	{
		strItem = _T("Default Menu Button Action");

	}	break;
	}

	MessageBox(strItem);
}

void CImageProcToolDlg::OnBnClickedRange1Ok()
{
	CString strRange;
	GetDlgItem(IDC_EDIT1)->GetWindowText(strRange);
	int tmp = _ttoi(strRange);
	if (tmp != m_i32SliderMin)
	{
		m_i32SliderMin = tmp;
		((CSliderCtrl*)GetDlgItem(IDC_SLIDER2))->SetRange(m_i32SliderMin, m_i32SliderMax);
		m_i32SliderPos = (m_i32SliderPos < m_i32SliderMin) ? m_i32SliderMin : m_i32SliderPos;
		
		strRange.Format(_T("%d"), m_i32SliderPos);
		GetDlgItem(IDC_STATIC_POS)->SetWindowText(strRange);
	}
}


void CImageProcToolDlg::OnBnClickedRange2Ok()
{
	CString strRange;
	GetDlgItem(IDC_EDIT2)->GetWindowText(strRange);
	int tmp = _ttoi(strRange);
	if (tmp != m_i32SliderMax)
	{
		m_i32SliderMax = tmp;
		((CSliderCtrl*)GetDlgItem(IDC_SLIDER2))->SetRange(m_i32SliderMin, m_i32SliderMax);
		m_i32SliderPos = (m_i32SliderPos > m_i32SliderMax) ? m_i32SliderMax : m_i32SliderPos; 
		
		strRange.Format(_T("%d"), m_i32SliderPos);
		GetDlgItem(IDC_STATIC_POS)->SetWindowText(strRange);
	}
}


void CImageProcToolDlg::OnApplyArithmetic(eFUNCTYPE funcType, int iValue)
{
	//CImagePopupDlg* pImagePopup = m_vecImagePopup[m_i32CurPopupIdx];

	CString strItem;

	switch (funcType)
	{
	case ARITH_ADD:
		strItem = _T("Add");
		break;

	case ARITH_SUBTRACT:
		strItem = _T("Subtract");
		break;

	case ARITH_DIFFERENCE:
		strItem = _T("Difference");
		break;

	case ARITH_MULTIPLY:
		strItem = _T("Multiply");
		break;

	case ARITH_DIVIDE:
		strItem = _T("Divide");
		break;

	default:
		strItem = _T("Default Menu Button Action");
		break;
	}



	MessageBox(strItem);
}


//
//void CImageProcToolDlg::OnClose()
//{
//
//	/*통일 규칙(단일 규칙)
//	모든 modeless 다이얼로그는 반드시 new로 생성 후 Create()
//	부모는 절대 delete 하지 않는다.
//	부모는 닫을 때 DestroyWindow()만 호출하고, 포인터/컨테이너에서 제거만 한다.
//	자식(modeless)은 PostNcDestroy()에서 delete this로 자기 삭제
//	자식이 OnDestroy/OnNcDestroy에서 부모에게 “나 제거해라” 콜백을 할 수 있으나,
//	전체 닫기(RemoveAll)중에는 재진입 erase를 막는 방어가 필요.*/
//
//
//
//	CDialogEx::OnClose();
//}




void CImageProcToolDlg::OnBnClickedValue1Ok()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}


void CImageProcToolDlg::OnBnClickedValue2Ok()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}


void CImageProcToolDlg::OnBnClickedHistogramstretch()
{


	if (m_MainImage.IsNull())
	{
		MessageBox(_T("이미지가 없습니다."));
		return;
	}

	cv::Mat frame = m_MatImage.clone();
	HistogramStretch(frame, frame, m_i32SliderPos);


	CImage out;
	MatToCImage(frame, m_MainImage);
	(m_MainImage).Save(L"blur.bmp");

	Invalidate();
	UtilsShowImg("HistogramStretch", frame);

	/*CSliderCtrl* pSlidCtrl = (CSliderCtrl*)GetDlgItem(IDC_SLIDER1);
	CMainFrame* pMain = (CMainFrame*)AfxGetApp()->m_pMainWnd;
	COpenCVPlatDoc* pDoc = (COpenCVPlatDoc*)pMain->GetActiveDocument();
	COpenCVPlatView* pView = (COpenCVPlatView*)pMain->GetActiveView();*/

	frame.release();
}
