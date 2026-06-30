#ifndef CANVAS_H_
#define CANVAS_H_

#include "math.hpp"
#include <cmath>
#include <algorithm>
#include <bit>
#include <vector>

union Color {
	struct { uint8_t b, g, r, a;};
	uint32_t color;

	constexpr Color(uint32_t color) noexcept
		: color(color) {}
	constexpr Color(uint8_t r, uint8_t g, uint8_t b, uint8_t a) noexcept
		: r(r), g(g), b(b), a(a) {}

	Color Shading(const Triangle& tri, const Matrix4x4& world, const Vector4& light) const noexcept;
};

class Canvas {
public:
	explicit Canvas(uint32_t* buffer, int width, int height) noexcept;

	void Clear(Color color) noexcept;
	void DrawPixel(int x, int y, Color color) noexcept;
	void DrawLine(int x0, int y0, int x1, int y1, Color color) noexcept;
	void DrawTriangle(const Vector4& v0, const Vector4& v1, const Vector4& v2, Color color) noexcept;

private:
	int m_width, m_height, m_total;
	Color* m_buffer;
	std::vector<float> m_depthBuffer;

	static float Edge(const Vector4& v0, const Vector4& v1, const Vector4& v2);
};

#endif