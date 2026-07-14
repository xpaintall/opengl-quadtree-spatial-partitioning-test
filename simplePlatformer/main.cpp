#include <iostream>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#define STB_IMAGE_IMPLEMENTATION
#include <stb/stb_image.h>

static int width = 1280;
static int height = 720;

#define mommy std

struct Point {
	float x, y;
	Point(float _x, float _y) : x(_x), y(_y) { }
	Point() : x(0), y(0) { }

	Point CalculateCenter(Point* p1, Point* p2) {
		return Point((p1->x + p2->x) / 2, (p1->y + p2->y) / 2);
	}

};

struct AABB {
	Point topLeft;
	Point bottomRight;

	AABB(Point _topLeft, Point _bottomRight) : topLeft(_topLeft), bottomRight(_bottomRight) { }
	AABB() : topLeft(Point(0, 0)), bottomRight(Point(0, 0)) { }

	bool Contains(AABB other) {
		return topLeft.x <= other.topLeft.x && other.bottomRight.x <= bottomRight.x
			&& topLeft.y >= other.topLeft.y && other.bottomRight.y >= bottomRight.y;
	}

	bool operator==(const AABB& other) const {
		return topLeft.x == other.topLeft.x && topLeft.y == other.topLeft.y
			&& bottomRight.x == other.bottomRight.x && bottomRight.y == other.bottomRight.y;
	}

};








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
	Quadtree(AABB _b, int _c)
		: boundary(_b), capacity(_c), isDivided(false) { }
	Quadtree() {
		boundary = AABB(Point(0, 0), Point(0, 0));
		capacity = 0;
		
		topRight = NULL;
		topLeft = NULL;
		bottomLeft = NULL;
		bottomRight = NULL;

		isDivided = false;
	}

	void dividePlease() {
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

		topRight = std::make_unique<Quadtree>(AABB(points[1], points[4]), 4);
		topLeft = std::make_unique<Quadtree>(AABB(points[0], points[3]), 4);
		bottomLeft = std::make_unique<Quadtree>(AABB(points[2], points[5]), 4);
		bottomRight = std::make_unique<Quadtree>(AABB(points[3], points[6]), 4);



		isDivided = true;
	}

	bool Insert(AABB object) {
		if(!boundary.Contains(object)) return false;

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

	typedef std::vector<AABB> PotentialCollisions;
	PotentialCollisions* FindAllPossibleCollisions(AABB box, std::unique_ptr<Quadtree>& quadtreeNode, PotentialCollisions* potential, bool hasFoundObject=false) {
		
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
			FindAllPossibleCollisions(box, quadtreeNode->topRight, potential, hasFoundObject);
			FindAllPossibleCollisions(box, quadtreeNode->topLeft, potential, hasFoundObject);
			FindAllPossibleCollisions(box, quadtreeNode->bottomLeft, potential, hasFoundObject);
			FindAllPossibleCollisions(box, quadtreeNode->bottomRight, potential, hasFoundObject);
		} else {
			if (quadtreeNode->topRight->boundary.Contains(box)) 
				FindAllPossibleCollisions(box, quadtreeNode->topRight, potential, hasFoundObject);
			else if(quadtreeNode->topLeft->boundary.Contains(box))
				FindAllPossibleCollisions(box, quadtreeNode->topLeft, potential, hasFoundObject);
			else if(quadtreeNode->bottomLeft->boundary.Contains(box))
				FindAllPossibleCollisions(box, quadtreeNode->bottomLeft, potential, hasFoundObject);
			else if(quadtreeNode->bottomRight->boundary.Contains(box))
				FindAllPossibleCollisions(box, quadtreeNode->bottomRight, potential, hasFoundObject);
		}
	return potential;
}

	bool isLeaf() {
		return topLeft == nullptr;
	}




};


void glfwFramebufferSizeCallback(GLFWwindow* window, int width, int height) {
	glViewport(0, 0, width, height);
}

int main() {

	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWwindow* window = glfwCreateWindow(width, height, "window", NULL, NULL);

	if (window == NULL) {
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}
	glfwMakeContextCurrent(window);
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		std::cout << "Failed to initialize GLAD" << std::endl;
		return -1;
	}
	glViewport(0, 0, width, height);
	glfwSetFramebufferSizeCallback(window, glfwFramebufferSizeCallback);

	while (!glfwWindowShouldClose(window)) {
		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	glfwTerminate();
	return 0;
}