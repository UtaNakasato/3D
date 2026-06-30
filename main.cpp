#include "windows.hpp"
#include "canvas.hpp"
#include "rasterizer.hpp"
#include "mesh.hpp"

int WINAPI wWinMain(_In_ HINSTANCE hInst, _In_opt_ HINSTANCE hPrevInst, _In_ LPWSTR cmdLn, _In_ int cmdShow) {
	constexpr int width = 800, height = 800;
	constexpr float fWidth = static_cast<float>(width);
	constexpr float fHeight = static_cast<float>(height);

	Color white(255, 255, 255, 0);
	Color black(0, 0, 0, 0);
	auto light = Vector4(0.5f, -1.0f, 0.3f, 0.0f).Normalized();

	Window window(hInst, cmdShow, L"SIMD Test", width, height);
	Canvas canvas(window.GetBuffer(), width, height);

	Mesh teapot("./teapot.obj");
	float rotateY = 10.0f;

	while (window.Update()) {
		rotateY += 0.1f;

		canvas.Clear(white);

		auto world = Matrix4x4::Translation(0.0f, -1.0f, 5.0f) * Matrix4x4::RotationY(rad(rotateY));
		auto view = Matrix4x4::LookAt(Vector4(0.0f, 0.0f, 0.0f), Vector4(0.0f, 0.0f, 5.0f, 0.0f), Vector4(0.0f, 1.0f, 0.0f, 0.0f));
		auto proj = Matrix4x4::Perspective(rad(80.0f), fWidth / fHeight, 0.1f, 100.0f);

		auto wvp = proj * view * world;

		for (const auto& tri : teapot.tris) {
			auto p0 = Rasterizer::TransformVertex(tri.p[0], wvp, fWidth, fHeight);
			auto p1 = Rasterizer::TransformVertex(tri.p[1], wvp, fWidth, fHeight);
			auto p2 = Rasterizer::TransformVertex(tri.p[2], wvp, fWidth, fHeight);

			canvas.DrawTriangle(p0, p1, p2, black.Shading(tri, world, light));
		}

		window.Present();
	}

	return 0;
}