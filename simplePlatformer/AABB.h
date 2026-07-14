#pragma once
#include "Point.h"

struct AABB {
	Point topLeft;
	Point bottomRight;

	AABB(Point _topLeft, Point _bottomRight);
	AABB();

	bool Contains(AABB other);

	bool operator==(const AABB& other) const;

};