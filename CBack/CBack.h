#pragma once
#include "easyx.h"
class CBack {
public:
	IMAGE m_img;
	IMAGE end_img;

	int m_x;
	int m_y;
	CBack();
	~CBack();

public:
	void init();
	void draw();
	
};
