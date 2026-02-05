#pragma once

#include "ChloeDefine.h"

class CGzImage
{
public:
	int start_x;
	int start_y;
	int width;
	int height;
	cv::Mat m_Image;
	UINT64 timestamp;
	UINT32 nIndex;
	float center_x;
	float center_y;
	float radius;

public:
	CGzImage(void);
	~CGzImage(void);
	void Empty();
	void Reset();
	CGzImage& operator=(const CGzImage& src);
	CGzImage& operator=(const cv::Mat* pSrc);
};

class CGzPreviewBuffer
{
private:
	UINT32 writeframeindex1;
	UINT32 writeframeindex2;
	UINT32 readframeindex1;
	UINT32 readframeindex2;
	CGzImage m_CamImages[PREVIEW_BUFFER_SIZE][GZ_CAMERA_MAX];
public:
	CGzPreviewBuffer();
	~CGzPreviewBuffer();
	bool Alloc();
	void Reset();
	void Empty();
	CGzImage* GetWriteImage(eGzCamera cam);
	void IncreaseFrameIndex(eGzCamera cam);
	CGzImage* GetReadImage(eGzCamera cam);
	CGzImage* GetImageAt(int index, eGzCamera cam);
	bool ToFiles(CString shotdb_dir);
	bool FromFiles(CString shotdb_dir);
};

class CGzShotBuffer
{
private:
	CGzImage m_ReadyImages[GZ_CAMERA_MAX];
	CGzImage m_CamImages[SHOT_BUFFER_SIZE][GZ_CAMERA_MAX];
public:
	CGzShotBuffer();
	~CGzShotBuffer();
	bool Alloc();
	void Reset();
	void Empty();
	CGzImage* GetReadyImage(eGzCamera cam);
	CGzImage* GetTrajImage(int index, eGzCamera cam);
	CGzImage* GetImageAt(int index, eGzCamera cam);
	bool ToFiles(CString shotdb_dir);
	bool FromFiles(CString shotdb_dir);
};