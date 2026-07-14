#include <memory>
#include <iostream>
#include <vector>
#include "Quadtree.h"

Quadtree::Quadtree(AABB _b, int _c) : boundary(_b), capacity(_c), isDivided(false) { }

Quadtree::Quadtree() {
	boundary = AABB(Point(0, 0), Point(0, 0));
	capacity = 0;

	topRight = NULL;
	topLeft = NULL;
	bottomLeft = NULL;
	bottomRight = NULL;

	isDivided = false;
}

std::vector<AABB> Quadtree::GetObjects() {
	return objects;
}

void Quadtree::dividePlease() {
	Point topLeftPoint = boundary.topLeft;
	Point bottomRightPoint = boundary.bottomRight;

	float x = (bottomRightPoint.x - topLeftPoint.x) / 2; float y = (topLeftPoint.y - bottomRightPoint.y) / 2;
	int indicies[7] = { 1,2,4,5,6,8,9 };


	std::vector<Point> points;

	for (int i : indicies) {
		Point calculated(
			topLeftPoint.x + ((i - 1) % 3 * x),
			topLeftPoint.y - (int)((i - 1) / 3 * y)
		);

		points.push_back(calculated);
	}

	topRight = std::make_unique<Quadtree>(AABB(points[1], points[4]), capacity);
	topLeft = std::make_unique<Quadtree>(AABB(points[0], points[3]), capacity);
	bottomLeft = std::make_unique<Quadtree>(AABB(points[2], points[5]), capacity);
	bottomRight = std::make_unique<Quadtree>(AABB(points[3], points[6]), capacity);



	isDivided = true;
}

bool Quadtree::Insert(AABB object) {
	if (!boundary.Contains(object)) return false;

	if (isDivided) {
		if (topRight->Insert(object)) return true;
		if (topLeft->Insert(object)) return true;
		if (bottomLeft->Insert(object)) return true;
		if (bottomRight->Insert(object)) return true;

		objects.push_back(object);
		return true;
	}

	objects.push_back(object);

	if (objects.size() >= capacity) {
		dividePlease();

		std::vector<AABB> toRedistribute;
		std::swap(toRedistribute, objects);

		for (const auto& obj : toRedistribute) {
			if (topRight->Insert(obj)) continue;
			if (topLeft->Insert(obj)) continue;
			if (bottomLeft->Insert(obj)) continue;
			if (bottomRight->Insert(obj)) continue;

			objects.push_back(obj);
		}


	}

	return true;
}

Quadtree::PotentialCollisions* Quadtree::FindAllPossibleCollisions(AABB box, Quadtree* quadtreeNode, PotentialCollisions* potential, bool hasFoundObject) {

	const auto& vecs = quadtreeNode->objects;
	for (AABB object : vecs) {
		if (object != box) {
			potential->push_back(object);
		}
		else {
			hasFoundObject = true;
		}
	}

	if (quadtreeNode->isLeaf())
		return potential;

	if ((hasFoundObject)) {
		FindAllPossibleCollisions(box, quadtreeNode->topRight.get(), potential, hasFoundObject);
		FindAllPossibleCollisions(box, quadtreeNode->topLeft.get(), potential, hasFoundObject);
		FindAllPossibleCollisions(box, quadtreeNode->bottomLeft.get(), potential, hasFoundObject);
		FindAllPossibleCollisions(box, quadtreeNode->bottomRight.get(), potential, hasFoundObject);
		}
	else {
		if (quadtreeNode->topRight->boundary.Contains(box))
			FindAllPossibleCollisions(box, quadtreeNode->topRight.get(), potential, hasFoundObject);
		else if (quadtreeNode->topLeft->boundary.Contains(box))
			FindAllPossibleCollisions(box, quadtreeNode->topLeft.get(), potential, hasFoundObject);
		else if (quadtreeNode->bottomLeft->boundary.Contains(box))
			FindAllPossibleCollisions(box, quadtreeNode->bottomLeft.get(), potential, hasFoundObject);
		else if (quadtreeNode->bottomRight->boundary.Contains(box))
			FindAllPossibleCollisions(box, quadtreeNode->bottomRight.get(), potential, hasFoundObject);
	}
	return potential;
}

void Quadtree::DebugPrint(int depth) {
	for (int i = 0; i < depth; i++)
		std::cout << "  ";

	std::cout << "Node: "
		<< boundary.topLeft.x << ","
		<< boundary.topLeft.y
		<< " -> "
		<< boundary.bottomRight.x << ","
		<< boundary.bottomRight.y
		<< " Objects: "
		<< objects.size()
		<< "\n";


	if (!isLeaf())
	{
		topLeft->DebugPrint(depth + 1);
		topRight->DebugPrint(depth + 1);
		bottomLeft->DebugPrint(depth + 1);
		bottomRight->DebugPrint(depth + 1);
	}
}

bool Quadtree::isLeaf() {
	return topLeft == nullptr;
}
