#include "object.h"
#include "function.h"
#include <cmath>

CObject::CObject(int _type)
{
	switch (_type)
	{
	case 0:
		pos.x = WINDOW_WIDTH / 2;
		pos.y = WINDOW_HEIGHT / 2 - 150;

		ImgWidth = 100;
		ImgHeight = 300;
		can = true;
		ID = (int)ObjID::POLYGON;
		break;
	case 1:
		pos.x = WINDOW_WIDTH / 2;
		pos.y = WINDOW_HEIGHT - 100;

		ImgWidth = 300;
		ImgHeight = 100;
		ID = (int)ObjID::WALL;
		break;
	case 2:
		pos.x = pos.y = 0;

		ImgWidth = ImgHeight = 50;
		break;
	}

	angle = 0;
	rc = 0.5f;
	inv_mass = 1.0f;
	vertex_num = 4;

	//í∏ì_ÇÃèâä˙âª
	Vector v = { -ImgWidth / HALF, -ImgHeight / HALF };
	vertexs_vec.push_back(v);
	v = { ImgWidth / HALF, -ImgHeight / HALF };
	vertexs_vec.push_back(v);
	v = { ImgWidth / HALF,ImgHeight / HALF };
	vertexs_vec.push_back(v);
	v = { -ImgWidth / HALF,ImgHeight / HALF };
	vertexs_vec.push_back(v);

	for (int i = 0; i < vertex_num; i++)
	{
		int j = i + 1;
		if (j == vertex_num)j = 0;

		Poly poly;

		Point p = { pos.x,pos.y };
		float a = 0;
		poly.vertex.push_back(p);
		poly.angle.push_back(a);
		p = { pos.x + vertexs_vec[i].x,pos.y + vertexs_vec[i].y };
		a = GetAngle(vertexs_vec[i]);
		poly.vertex.push_back(p);
		poly.angle.push_back(a);
		p = { pos.x + vertexs_vec[j].x,pos.y + vertexs_vec[j].y };
		a = GetAngle(vertexs_vec[j]);
		poly.vertex.push_back(p);
		poly.angle.push_back(a);

		tri.push_back(poly);
	}
}

int CObject::Action(const ObjList& base, ObjList& add_list)
{
	if (can)
	{
		vec.x = 0.0f; 
		vec.y += g * inv_mass;//èdóÕÅ~éøó 

		if (CheckHitKey(KEY_INPUT_W))vec.y = -5.0f;
		if (CheckHitKey(KEY_INPUT_S))vec.y = 5.0f;
		if (CheckHitKey(KEY_INPUT_A))vec.x = -5.0f;
		if (CheckHitKey(KEY_INPUT_D))vec.x = 5.0f;

		if (CheckHitKey(KEY_INPUT_I))angle++;
		if (CheckHitKey(KEY_INPUT_U))angle--;

		if (angular_velocity != 0)
		{
			if (angular_velocity > 0)
				angular_velocity-=2;
			else if (angular_velocity < 0)
				angular_velocity+=2;
		}
		const float angularDamping = 0.1f; // 1ïbÇ†ÇΩÇËÇÃå∏êäÇÃã≠Ç≥

		angle += angular_velocity;//äpìxëùâ¡
		angle_base += angular_velocity;
		//äpìxÇ0Ç©ÇÁ360ÇÃîÕàÕÇ…ê›íË
		if (angle < 0)
			angle = 360;
		else if (angle > 360)
			angle = 0;

		angular_velocity *= std::exp(-angularDamping);//Ç‰Ç¡Ç≠ÇËå∏êäÇ≥ÇπÇÈ
		if (std::fabs(angular_velocity) < 0.01f)//îÕàÕì‡Ç»ÇÁ0Ç∆Ç∑ÇÈ
			angular_velocity = 0.0f;

		//í‚é~éûÇÃâÒì]ãììÆÇê›íËÇ∑ÇÈ
		if (vec.y < 1.0f && vec.y > -1.0f)
		{
			int a = (int)angle % 180;//ó]ÇËÇéZèoÇµãììÆÇê›íË
			if (a == 0 || a == 90 || a == 180)//äpìxÇ™è€å¿Ç≤Ç∆ÇÃã´äEÇ»ÇÁÉXÉLÉbÉv
			{
				angular_velocity = 0.0f;
				return 0;
			}
			//äpìxìIÇ…ïâÇÃï˚Ç…åXÇ≠éû
			if (a > 0 && a < 45 || a > 90 && a < 135)
				angle--;
			//äpìxìIÇ…ê≥ÇÃï˚Ç…åXÇ≠Ç∆Ç´
			else if (a >= 45 && a < 90 || a >= 135 && a <= 179)
				angle++;
		}

		//ç¿ïWçXêVèàóù
		UpDateVertexPosition_Screen(this);
		/* {
			//à⁄ìÆèàóù
			pos.x += vec.x;
			pos.y += vec.y;

			Vector return_vec{ 0,0 };
			for (int i = 0; i < vertex_num; i++)
			{
				int j = i + 1;
				if (j == vertex_num)j = 0;

				Vector vertex_vec;
				float length, a, rad;

				tri[i].vertex[0] = { pos.x,pos.y };



				//tri[i].vertex[1] = { pos.x + vertexs_vec[i].x,pos.y + vertexs_vec[i].y};
				length = Vector_Length(vertexs_vec[i]);
				a = tri[i].angle[1] + angle;
				if (a >= 360.0f)a -= 360.0f;
				rad = a * (M_PI / 180.0f);
				vertex_vec = { (float)cos(rad),-(float)sin(rad) };
				vertex_vec = Vector_SetLength(vertex_vec, length);
				tri[i].vertex[1] = { pos.x + vertex_vec.x,pos.y + vertex_vec.y };



				//tri[i].vertex[2] = { pos.x + vertexs_vec[j].x,pos.y + vertexs_vec[j].y };
				length = Vector_Length(vertexs_vec[j]);
				a = tri[i].angle[2] + angle;
				if (a >= 360.0f)a -= 360.0f;
				rad = a * (M_PI / 180.0f);
				vertex_vec = { (float)cos(rad),-(float)sin(rad) };
				vertex_vec = Vector_SetLength(vertex_vec, length);
				tri[i].vertex[2] = { pos.x + vertex_vec.x,pos.y + vertex_vec.y };



				if (tri[i].vertex[1].y > WINDOW_HEIGHT)
				{
					return_vec.y = WINDOW_HEIGHT - tri[i].vertex[1].y;
					vec.y = 0;
				}
				else if (tri[i].vertex[2].y > WINDOW_HEIGHT)
				{
					return_vec.y = WINDOW_HEIGHT - tri[i].vertex[2].y;
					vec.y = 0;
				}
			}

			pos.x += return_vec.x;
			pos.y += return_vec.y;
		}*/
	}

	return 0;
}

void CObject::Draw()
{
	DrawCircle(pos.x, pos.y, 4, 0xff0000, true);

	/*for (int i = 0; i < vertexs_vec.size(); i++)
	{
		int j = i + 1;
		if (j == vertexs_vec.size())j = 0;
		DrawLine(pos.x + vertexs_vec[i].x, pos.y + vertexs_vec[i].y, pos.x + vertexs_vec[j].x, pos.y + vertexs_vec[j].y, 0xffffff, true);
	}*/
	for (int i = 0; i < tri.size(); i++)
	{
		//int i = 0;
		DrawLine(tri[i].vertex[0].x, tri[i].vertex[0].y, tri[i].vertex[1].x, tri[i].vertex[1].y, 0xffffff, true);
		DrawLine(tri[i].vertex[1].x, tri[i].vertex[1].y, tri[i].vertex[2].x, tri[i].vertex[2].y, 0xffffff, true);
		DrawLine(tri[i].vertex[2].x, tri[i].vertex[2].y, tri[i].vertex[0].x, tri[i].vertex[0].y, 0xffffff, true);
	}
	switch ((int)ImgWidth)
	{
	case 100:
		DrawFormatString(WINDOW_WIDTH / 2, 0, 0xffffff, "%f:%f", tri[0].vertex[1].x, tri[0].vertex[1].y);
		if (vertex_hit)
			DrawString(0, 20, "ècìñÇΩÇ¡ÇΩ", 0xffffff);
		DrawFormatString(0, 40, 0xffffff, "%f", vec.y);
		break;
	case 300:
		DrawFormatString(WINDOW_WIDTH / 2, 20, 0xffffff, "%f:%f", tri[0].vertex[1].x, tri[0].vertex[1].y);
		if (vertex_hit)
			DrawString(0, 40, "â°ìñÇΩÇ¡ÇΩ", 0xffffff);
		break;
	}
}
