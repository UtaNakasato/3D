#ifndef MATH_H_
#define MATH_H_

#include <xmmintrin.h>
#include <emmintrin.h>
#include <pmmintrin.h>
#include <intrin.h>
#include <cmath>
#include <numbers>

struct alignas(16) Vector4 {
	union {
		struct { float x, y, z, w; };
		__m128 simd;
		float v[4];
	};

	Vector4(float x, float y, float z, float w = 1.0f) noexcept;
	Vector4(__m128 simd) noexcept;

	Vector4 operator+(const Vector4& other) const noexcept;
	Vector4 operator-(const Vector4& other) const noexcept;
	Vector4 operator*(float scalar) const noexcept;
	float Dot(const Vector4& other) const noexcept;
	Vector4 Cross(const Vector4& other) const noexcept;
	Vector4 Normalized() noexcept;
};

struct alignas(16) Matrix4x4 {
	union {
		float m[4][4];
		__m128 col[4];
	};

	Matrix4x4() noexcept;

	Vector4 operator*(const Vector4& v) const noexcept;
	Matrix4x4 operator*(const Matrix4x4& other) const noexcept;

	static Matrix4x4 Translation(float x, float y, float z) noexcept;
	static Matrix4x4 RotationY(float rad) noexcept;
	static Matrix4x4 LookAt(const Vector4& eye, const Vector4& focus, const Vector4& up) noexcept;
	static Matrix4x4 Perspective(float fovRad, float aspect, float nearZ, float farZ) noexcept;
};

struct Triangle {
	Vector4 p[3];
};

inline constexpr float rad(float deg) noexcept {
	return deg * std::numbers::pi_v<float> / 180.0f;
}

#endif