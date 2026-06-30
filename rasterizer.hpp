#ifndef RASTERIZER_H_
#define RASTERIZER_H_

#include "math.hpp"

class Rasterizer {
public:
	static Vector4 TransformVertex(const Vector4& v, const Matrix4x4& wvp, float width, float height) noexcept;
};

#endif