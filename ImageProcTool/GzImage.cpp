
#include "pch.h"
#include "GzImage.h"

CGzImage::CGzImage(void)
{
}

CGzImage::~CGzImage(void)
{
	if (!m_Image.empty())
	{
		m_Image.release();//delete &m_Image;
	}
}

void CGzImage::Empty()
{
	center_x = center_y = radius = 0.0;
	start_x = start_y = width = height = 0;
	timestamp = 0;
	nIndex = 0;
	if (!m_Image.empty())
	{
		m_Image.release();//delete &m_Image;
	}
}

void CGzImage::Reset()
{
	center_x = center_y = radius = 0.0;
	start_x = start_y = width = height = 0;

	//m_Image = cv::Mat();

	timestamp = 0;
	nIndex = 0;
}

CGzImage& CGzImage::operator=(const CGzImage& src)
{

	center_x = src.center_x;
	center_y = src.center_y;
	radius = src.radius;
	start_x = src.start_x;
	start_y = src.start_y;
	m_Image = src.m_Image.clone();
	width = m_Image.cols;
	height = m_Image.rows;
	timestamp = src.timestamp;
	nIndex = src.nIndex;

	return *this;
}

CGzImage& CGzImage::operator=(const cv::Mat* pSrc)
{
	if (pSrc == NULL)
		return *this;
	m_Image = pSrc->clone();
	width = pSrc->cols;
	height = pSrc->rows;

	return *this;
}

CGzPreviewBuffer::CGzPreviewBuffer(void)
{
	writeframeindex1 = 0;
	writeframeindex2 = 0;
	readframeindex1 = 0;
	readframeindex2 = 0;

	Alloc();
}

CGzPreviewBuffer::~CGzPreviewBuffer(void)
{
	Empty();
}

bool CGzPreviewBuffer::Alloc()
{
	bool bResult = true;
	for (int i = 0; i < PREVIEW_BUFFER_SIZE; i++)
	{
		m_CamImages[i][GZ_CAMERA_BOTTOM].m_Image = cv::Mat(cv::Size(READY_IMAGE_WIDTH, READY_IMAGE_HEIGHT), CV_8UC1);
		if (m_CamImages[i][GZ_CAMERA_BOTTOM].m_Image.empty())
		{
			TRACE("CGzPreviewBuffer::Alloc() : image creation failed.\n");
			bResult = false;
		}
		m_CamImages[i][GZ_CAMERA_TOP].m_Image = cv::Mat(cv::Size(READY_IMAGE_WIDTH, READY_IMAGE_HEIGHT), CV_8UC1);
		if (m_CamImages[i][GZ_CAMERA_TOP].m_Image.empty())
		{
			TRACE("CGzPreviewBuffer::Alloc() : image creation failed.\n");
			bResult = false;
		}
	}

	return bResult;
}

CGzImage* CGzPreviewBuffer::GetWriteImage(eGzCamera cam)
{
	CGzImage* pImg = NULL;

	if (cam != GZ_CAMERA_BOTTOM && cam != GZ_CAMERA_TOP)
		return NULL;

	if (cam == GZ_CAMERA_BOTTOM)
	{
		//TRACE("WRITE_CAM1_INDEX= %d(%d)\n", writeframeindex1%PREVIEW_BUFFER_SIZE, writeframeindex1);
		pImg = &m_CamImages[writeframeindex1 % PREVIEW_BUFFER_SIZE][cam];
	}
	else
	{
		pImg = &m_CamImages[writeframeindex2 % PREVIEW_BUFFER_SIZE][cam];
	}

	return pImg;
}

void CGzPreviewBuffer::IncreaseFrameIndex(eGzCamera cam)
{
	if (cam != GZ_CAMERA_BOTTOM && cam != GZ_CAMERA_TOP)
		return;

	if (cam == GZ_CAMERA_BOTTOM)
	{
		readframeindex1 = writeframeindex1;
		writeframeindex1++;
	}
	else
	{
		readframeindex2 = writeframeindex2;
		writeframeindex2++;
	}

}
CGzImage* CGzPreviewBuffer::GetReadImage(eGzCamera cam)
{
	if (cam != GZ_CAMERA_BOTTOM && cam != GZ_CAMERA_TOP)
		return NULL;

	if (cam == GZ_CAMERA_BOTTOM)
	{
		//TRACE("READ_CAM1_INDEX= %d(%d)\n", readframeindex1%PREVIEW_BUFFER_SIZE, readframeindex1);

		return &m_CamImages[readframeindex1 % PREVIEW_BUFFER_SIZE][cam];
	}
	else
		return &m_CamImages[readframeindex2 % PREVIEW_BUFFER_SIZE][cam];
}

CGzImage* CGzPreviewBuffer::GetImageAt(int index, eGzCamera cam)
{
	if (index < 0 || index >(PREVIEW_BUFFER_SIZE - 1))
		return NULL;

	if (cam != GZ_CAMERA_BOTTOM && cam != GZ_CAMERA_TOP)
		return NULL;

	return &m_CamImages[index][cam];
}

void CGzPreviewBuffer::Reset()
{
	writeframeindex1 = 0;
	writeframeindex2 = 0;
	readframeindex1 = 0;
	readframeindex2 = 0;

	for (int idx = 0; idx < PREVIEW_BUFFER_SIZE; idx++)
	{
		for (int camIndex = 0; camIndex < GZ_CAMERA_MAX; camIndex++)
		{
			m_CamImages[idx][camIndex].Reset();
		}
	}
}

void CGzPreviewBuffer::Empty()
{
	writeframeindex1 = 0;
	writeframeindex2 = 0;
	readframeindex1 = 0;
	readframeindex2 = 0;

	for (int idx = 0; idx < PREVIEW_BUFFER_SIZE; idx++)
	{
		for (int camIndex = 0; camIndex < GZ_CAMERA_MAX; camIndex++)
		{
			m_CamImages[idx][camIndex].Empty();
		}
	}
}

bool CGzPreviewBuffer::ToFiles(CString shotdb_dir)
{
	char filename[MAX_PATH];

	USES_CONVERSION;

	for (int frameIndex = 1; frameIndex < PREVIEW_BUFFER_SIZE; frameIndex++)
	{
		for (int camIndex = 0; camIndex < GZ_CAMERA_MAX; camIndex++)
		{
			if (!m_CamImages[frameIndex][camIndex].m_Image.empty())
			{
				if (camIndex == GZ_CAMERA_TOP)
				{
					sprintf(filename, "%s\\master_%0.2d.png", T2A(shotdb_dir), frameIndex);
					cv::imwrite(filename, m_CamImages[frameIndex][camIndex].m_Image);
				}
				if (camIndex == GZ_CAMERA_BOTTOM)
				{
					sprintf(filename, "%s\\slave_%0.2d.png", T2A(shotdb_dir), frameIndex);
					cv::imwrite(filename, m_CamImages[frameIndex][camIndex].m_Image);
				}

			}
		}
	}

	return true;
}

bool CGzPreviewBuffer::FromFiles(CString shotdb_dir)
{
	bool bResult = true;
	char filename[256];
	USES_CONVERSION;

	for (int frameIndex = 0; frameIndex < PREVIEW_BUFFER_SIZE; frameIndex++)
	{
		sprintf(filename, "%s\\master_%0.2d.png", T2A(shotdb_dir), frameIndex);
		if (IsFileExist(filename))
		{
			m_CamImages[frameIndex][GZ_CAMERA_TOP].m_Image = cv::imread(filename, 0);
		}
		else
		{
			bResult = false;
			break;
		}

		sprintf(filename, "%s\\slave_%0.2d.png", T2A(shotdb_dir), frameIndex);
		if (IsFileExist(filename))
		{
			m_CamImages[frameIndex][GZ_CAMERA_BOTTOM].m_Image = cv::imread(filename, 0);
		}
		else
		{
			bResult = false;
			break;
		}
	}

	return bResult;
}

CGzShotBuffer::CGzShotBuffer(void)
{
	Alloc();
}

CGzShotBuffer::~CGzShotBuffer(void)
{
	Empty();
}

bool CGzShotBuffer::Alloc()
{
	bool bResult = true;

	m_ReadyImages[GZ_CAMERA_BOTTOM].m_Image.create(cv::Size(READY_IMAGE_WIDTH, READY_IMAGE_HEIGHT), CV_8UC1);
	m_ReadyImages[GZ_CAMERA_TOP].m_Image.create(cv::Size(READY_IMAGE_WIDTH, READY_IMAGE_HEIGHT), CV_8UC1);

	for (int i = 0; i < SHOT_BUFFER_SIZE; i++)
	{
		m_CamImages[i][GZ_CAMERA_BOTTOM].m_Image.create(cv::Size(TRAJ_IMAGE_WIDTH, TRAJ_IMAGE_HEIGHT), CV_8UC1);
		if (m_CamImages[i][GZ_CAMERA_BOTTOM].m_Image.empty())
		{
			TRACE("CGzShotBuffer::Alloc() : image creation failed.\n");
			bResult = false;
		}
		m_CamImages[i][GZ_CAMERA_TOP].m_Image.create(cv::Size(TRAJ_IMAGE_WIDTH, TRAJ_IMAGE_HEIGHT), CV_8UC1);
		if (m_CamImages[i][GZ_CAMERA_TOP].m_Image.empty())
		{
			TRACE("CGzShotBuffer::Alloc() : image creation failed.\n");
			bResult = false;
		}
	}

	return bResult;
}

CGzImage* CGzShotBuffer::GetReadyImage(eGzCamera cam)
{
	if (cam != GZ_CAMERA_BOTTOM && cam != GZ_CAMERA_TOP)
		return NULL;

	return &m_ReadyImages[cam];
}

CGzImage* CGzShotBuffer::GetTrajImage(int index, eGzCamera cam)
{
	if (index < 0 || index >(SHOT_BUFFER_SIZE - 1))
		return NULL;

	if (cam != GZ_CAMERA_BOTTOM && cam != GZ_CAMERA_TOP)
		return NULL;

	return &m_CamImages[index][cam];
}

CGzImage* CGzShotBuffer::GetImageAt(int index, eGzCamera cam)
{
	if (index < 0 || index >(SHOT_BUFFER_SIZE - 1))
		return NULL;

	if (cam != GZ_CAMERA_BOTTOM && cam != GZ_CAMERA_TOP)
		return NULL;

	return &m_CamImages[index][cam];
}

void CGzShotBuffer::Reset()
{
	for (int camIndex = 0; camIndex < GZ_CAMERA_MAX; camIndex++)
	{
		m_ReadyImages[camIndex].Reset();

		for (int idx = 0; idx < SHOT_BUFFER_SIZE; idx++)
		{
			m_CamImages[idx][camIndex].Reset();
		}
	}
}

void CGzShotBuffer::Empty()
{
	for (int camIndex = 0; camIndex < GZ_CAMERA_MAX; camIndex++)
	{
		m_ReadyImages[camIndex].Empty();

		for (int idx = 0; idx < SHOT_BUFFER_SIZE; idx++)
		{
			m_CamImages[idx][camIndex].Empty();
		}
	}
}

bool CGzShotBuffer::ToFiles(CString shotdb_dir)
{
	char filename[MAX_PATH];

	USES_CONVERSION;

	// Save ready images
	sprintf(filename, "%s\\Top_Ready.png", T2A(shotdb_dir), 0);
	cv::imwrite(filename, m_ReadyImages[GZ_CAMERA_TOP].m_Image);
	sprintf(filename, "%s\\Bottom_Ready.png", T2A(shotdb_dir), 0);
	cv::imwrite(filename, m_ReadyImages[GZ_CAMERA_BOTTOM].m_Image);

	// Save trajectory images
	for (int frameIndex = 0; frameIndex < SHOT_BUFFER_SIZE; frameIndex++)
	{
		for (int camIndex = 0; camIndex < GZ_CAMERA_MAX; camIndex++)
		{
			if (!m_CamImages[frameIndex][camIndex].m_Image.empty())
			{
				if (camIndex == GZ_CAMERA_TOP)
				{
					sprintf(filename, "%s\\Top_%0.2d.png", T2A(shotdb_dir), frameIndex);

					cv::imwrite(filename, m_CamImages[frameIndex][camIndex].m_Image);
				}
				if (camIndex == GZ_CAMERA_BOTTOM)
				{
					sprintf(filename, "%s\\Bottom_%0.2d.png", T2A(shotdb_dir), frameIndex);
					cv::imwrite(filename, m_CamImages[frameIndex][camIndex].m_Image);
				}

			}
		}
	}

	// Save timestamp
	sprintf(filename, "%s\\timestamp.txt", T2A(shotdb_dir), 0);
	FILE* fp = fopen(filename, "wt");
	if (fp)
	{
		for (int frameIndex = 0; frameIndex < SHOT_BUFFER_SIZE; frameIndex++)
		{
			fprintf(fp, "[%d] top=%lu, bottom=%lu\n", frameIndex, m_CamImages[frameIndex][GZ_CAMERA_TOP].timestamp, m_CamImages[frameIndex][GZ_CAMERA_BOTTOM].timestamp);
		}
		fclose(fp);
	}

	return true;
}

bool CGzShotBuffer::FromFiles(CString shotdb_dir)
{
	bool bResult = true;
	char filename[256];
	USES_CONVERSION;

	sprintf(filename, "%s\\Top_Ready.png", T2A(shotdb_dir), 0);
	if (IsFileExist(filename))
	{
		m_ReadyImages[GZ_CAMERA_TOP].m_Image = cv::imread(filename, 0);
	}
	sprintf(filename, "%s\\Bottom_Ready.png", T2A(shotdb_dir), 0);
	if (IsFileExist(filename))
	{
		m_ReadyImages[GZ_CAMERA_BOTTOM].m_Image = cv::imread(filename, 0);
	}

	for (int frameIndex = 0; frameIndex < SHOT_BUFFER_SIZE; frameIndex++)
	{
		sprintf(filename, "%s\\Top_%0.2d.png", T2A(shotdb_dir), frameIndex);
		if (IsFileExist(filename))
		{
			m_CamImages[frameIndex][GZ_CAMERA_TOP].m_Image = cv::imread(filename, 0);
		}
		else
		{
			m_CamImages[frameIndex][GZ_CAMERA_TOP].m_Image = cv::Mat();
		}

		sprintf(filename, "%s\\Bottom_%0.2d.png", T2A(shotdb_dir), frameIndex);
		if (IsFileExist(filename))
		{
			m_CamImages[frameIndex][GZ_CAMERA_BOTTOM].m_Image = cv::imread(filename, 0);
		}
		else
		{
			m_CamImages[frameIndex][GZ_CAMERA_BOTTOM].m_Image = cv::Mat();
		}
	}

	sprintf(filename, "%s\\timestamp.txt", T2A(shotdb_dir), 0);
	FILE* fp = fopen(filename, "rt");
	if (fp)
	{
		int idx;
		for (int frameIndex = 0; frameIndex < SHOT_BUFFER_SIZE; frameIndex++)
		{
			fscanf(fp, "[%d] top=%lu, bottom=%lu\n", &idx, &m_CamImages[frameIndex][GZ_CAMERA_TOP].timestamp, &m_CamImages[frameIndex][GZ_CAMERA_BOTTOM].timestamp);
		}
		fclose(fp);
	}

	return bResult;
}
