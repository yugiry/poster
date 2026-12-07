#pragma once
#include "objBase.h"

class CScore_Bar :public BaseVector
{
public:
	CScore_Bar(Point p);
	int Action(const ObjList&,ObjList&);
	void Draw();

private:

	const int m_void{ 40 };
	const int m_gauge_width{ 30 };
	const int m_gauge_height{ 300 };

	const float m_max_gaige{ 1.0f };
	const float m_gauge_point{ 0.5f };

	float m_gauge_percent = m_gauge_percent;
	int m_gauge_size;
	int m_image_wither_tree{ -1 };
	int m_image_lived_tree{ -1 };
};