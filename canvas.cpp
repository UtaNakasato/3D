#include "canvas.hpp"

Color Color::Shading(const Triangle& tri, const Matrix4x4& world, const Vector4& light) const noexcept {
	auto w0 = world * tri.p[0];
	auto w1 = world * tri.p[1];
	auto w2 = world * tri.p[2];

	auto e0 = w1 - w0;
	auto e1 = w2 - w0;
	auto normal = e0.Cross(e1).Normalized();

	float intensity = std::max(0.0f, -normal.Dot(light));
	intensity = 0.2f + intensity * 0.8f;

	uint8_t c = static_cast<uint8_t>(std::clamp(intensity * 255.0f, 0.0f, 255.0f));
	return Color(c, c, c, 0);
}

Canvas::Canvas(uint32_t* buffer, int width, int height) noexcept
	: m_buffer(std::bit_cast<Color*>(buffer)), m_width(width), 
	  m_height(height), m_total(width * height),
	  m_depthBuffer(width * height, 1.0f) { }

float Canvas::Edge(const Vector4& v0, const Vector4& v1, const Vector4& v2) {
	return (v1.x - v0.x) * (v2.y - v0.y) - (v1.y - v0.y) * (v2.x - v0.x);
}

void Canvas::Clear(Color color) noexcept {
	if (!m_buffer) return;
	for (int i = 0; i < m_total; ++i) {
		m_buffer[i] = color;
		m_depthBuffer[i] = 1.0f;
	}
}

void Canvas::DrawPixel(int x, int y, Color color) noexcept {
	if (!m_buffer || x < 0 || m_width <= x || y < 0 || m_height <= y) return;
	m_buffer[y * m_width + x] = color;
}

void Canvas::DrawLine(int x0, int y0, int x1, int y1, Color color) noexcept {
	int dx = std::abs(x1 - x0);
	int dy = std::abs(y1 - y0);
	int sx = (x0 < x1) ? 1 : -1;
	int sy = (y0 < y1) ? 1 : -1;
	int e1 = dx - dy;
	while (true) {
		DrawPixel(x0, y0, color);
		if (x0 == x1 && y0 == y1) break;
		int e2 = e1 << 1;
		if (e2 > -dy) {
			e1 -= dy;
			x0 += sx;
		}
		if (e2 < dx) {
			e1 += dx;
			y0 += sy;
		}
	}
}

void Canvas::DrawTriangle(const Vector4& v0, const Vector4& v1, const Vector4& v2, Color color) noexcept {
	if (!m_buffer) return;
	int minX = static_cast<int>(std::floor(std::min({ v0.x, v1.x, v2.x })));
	int minY = static_cast<int>(std::floor(std::min({ v0.y, v1.y, v2.y })));
	int maxX = static_cast<int>(std::ceil(std::max({ v0.x, v1.x, v2.x })));
	int maxY = static_cast<int>(std::ceil(std::max({ v0.y, v1.y, v2.y })));

	minX = std::max(minX, 0);
	minY = std::max(minY, 0);
	maxX = std::min(maxX, m_width - 1);
	maxY = std::min(maxY, m_height - 1);

	float area = Edge(v0, v1, v2);
	if (area <= 0.0f) return;

	float rArea = 1.0f / area;

	for (int y = minY; y <= maxY; ++y) {
		for (int x = minX; x <= maxX; ++x) {
			Vector4 p(static_cast<float>(x) + 0.5f, static_cast<float>(y) + 0.5f, 0.0f);
			
			float w0 = Edge(v1, v2, p) * rArea;
			float w1 = Edge(v2, v0, p) * rArea;
			float w2 = 1.0f - w0 - w1;
			
			if (w0 >= 0 && w1 >= 0 && w2 >= 0) {
				float z = w0 * v0.z + w1 * v1.z + w2 * v2.z;

				int index = y * m_width + x;
				if (z < m_depthBuffer[index]) {
					m_buffer[index] = color;
					m_depthBuffer[index] = z;
				}
			}
		}
	}
}