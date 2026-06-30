#include "mesh.hpp"

Mesh::Mesh(std::string path) {
	std::ifstream f(path);

	if (!f.is_open())
		throw std::runtime_error("Failed to open file.");

	std::vector<Vector4> verts;
	std::stringstream s;

	while (!f.eof()) {
		char line[128];
		f.getline(line, 128);

		s.clear();
		s << line;

		char junk;

		if (line[0] == 'v') {
			Vector4 vert(0.0f, 0.0f, 0.0f);
			s >> junk >> vert.x >> vert.y >> vert.z;
			verts.push_back(vert);
		}
		
		if (line[0] == 'f') {
			int f[3];
			s >> junk >> f[0] >> f[1] >> f[2];
			tris.push_back({ verts[f[0] - 1], verts[f[1] - 1], verts[f[2] - 1] });
		}
	}
}