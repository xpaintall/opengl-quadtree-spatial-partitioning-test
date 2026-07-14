#pragma once

#include "Point.h"
#include "AABB.h"


class Quadtree {
	AABB boundary;
	int capacity;
	std::vector<AABB> objects;

	bool isDivided;

	std::unique_ptr<Quadtree> topRight;
	std::unique_ptr<Quadtree> topLeft;
	std::unique_ptr<Quadtree> bottomLeft;
	std::unique_ptr<Quadtree> bottomRight;

public:
	Quadtree(AABB _b, int _c);
	Quadtree();

	std::vector<AABB> GetObjects();

	void dividePlease();

	bool Insert(AABB object);

	typedef std::vector<AABB> PotentialCollisions;
	PotentialCollisions* FindAllPossibleCollisions(AABB box, Quadtree* quadtreeNode, PotentialCollisions* potential, bool hasFoundObject = false);

	void DebugPrint(int depth = 0);

	bool isLeaf();




};