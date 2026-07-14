#include "Point.h"
#include "AABB.h"


AABB::AABB(Point _topLeft, Point _bottomRight) : topLeft(_topLeft), bottomRight(_bottomRight) { }
AABB::AABB() : topLeft(Point(0, 0)), bottomRight(Point(0, 0)) { }

bool AABB::Contains(AABB other) {
	return topLeft.x <= other.topLeft.x && other.bottomRight.x <= bottomRight.x
			&& topLeft.y >= other.topLeft.y && other.bottomRight.y >= bottomRight.y;
}

bool AABB::operator==(const AABB& other) const {
	return topLeft.x == other.topLeft.x && topLeft.y == other.topLeft.y
		&& bottomRight.x == other.bottomRight.x && bottomRight.y == other.bottomRight.y;
}