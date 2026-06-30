#ifndef MESH_H_
#define MESH_H

#include "math.hpp"
#include <vector>
#include <fstream>
#include <sstream>

struct Mesh {
	std::vector<Triangle> tris;

	Mesh(std::string path);
};

#endif