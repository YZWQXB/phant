#include "CBack.h"
#include"../config/config.h"


CBack::CBack() :m_x(0), m_y(0) {


}
CBack::~CBack() {

}

void CBack::init()
{
	::loadimage(&m_img, L"../res/background1.jpg");
	
	
}

void CBack::draw()
{
	::putimage(m_x, m_y, &m_img);
}




