#include "Point.h"

Point::Point(float _x, float _y) : x(_x), y(_y) { }
Point::Point() : x(0), y(0) { }

Point Point::CalculateCenter(Point* p1, Point* p2) {
	return Point((p1->x + p2->x) / 2, (p1->y + p2->y) / 2);
}
