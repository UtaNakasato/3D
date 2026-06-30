#include "rasterizer.hpp"

Vector4 Rasterizer::TransformVertex(const Vector4& v, const Matrix4x4& wvp, float width, float height) noexcept {
	auto clip = wvp * v;
	float x = clip.x;
	float y = clip.y;
	float z = clip.z;
	
	if (clip.w > 0.0f) {
		float w = 1.0f / clip.w;
		x *= w;
		y *= w;
		z *= w;
	}

	return Vector4((x + 1.0f) * 0.5f * width, (1.0f - y) * 0.5f * height, z);
}