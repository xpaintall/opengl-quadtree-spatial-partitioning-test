#pragma once

struct Point {
	float x, y;
	Point(float _x, float _y);
	Point();

	Point CalculateCenter(Point* p1, Point* p2);

};