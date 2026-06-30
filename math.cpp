#include "math.hpp"

Vector4::Vector4(float x, float y, float z, float w) noexcept
	: simd(_mm_set_ps(w, z, y, x)) { }

Vector4::Vector4(__m128 simd) noexcept
	: simd(simd) { }

Vector4 Vector4::operator+(const Vector4& other) const noexcept {
	return Vector4(_mm_add_ps(simd, other.simd));
}

Vector4 Vector4::operator-(const Vector4& other) const noexcept {
	return Vector4(_mm_sub_ps(simd, other.simd));
}

Vector4 Vector4::operator*(float scalar) const noexcept {
	return Vector4(_mm_mul_ps(simd, _mm_set1_ps(scalar)));
}

float Vector4::Dot(const Vector4& other) const noexcept {
	return _mm_cvtss_f32(_mm_dp_ps(simd, other.simd, 0x77));
}

Vector4 Vector4::Cross(const Vector4& other) const noexcept {
	auto yzx1 = _mm_shuffle_ps(simd, simd, _MM_SHUFFLE(3, 0, 2, 1));
	auto zxy1 = _mm_shuffle_ps(simd, simd, _MM_SHUFFLE(3, 1, 0, 2));
	auto yzx2 = _mm_shuffle_ps(other.simd, other.simd, _MM_SHUFFLE(3, 0, 2, 1));
	auto zxy2 = _mm_shuffle_ps(other.simd, other.simd, _MM_SHUFFLE(3, 1, 0, 2));
	return Vector4(_mm_sub_ps(_mm_mul_ps(yzx1, zxy2), _mm_mul_ps(zxy1, yzx2)));
}

Vector4 Vector4::Normalized() noexcept {
	auto dp = _mm_dp_ps(simd, simd, 0x7F);
	auto rsqrt = _mm_rsqrt_ps(dp);
	return Vector4(_mm_mul_ps(simd, rsqrt));
}

Matrix4x4::Matrix4x4() noexcept {
	col[0] = _mm_set_ps(0.0f, 0.0f, 0.0f, 1.0f);
	col[1] = _mm_set_ps(0.0f, 0.0f, 1.0f, 0.0f);
	col[2] = _mm_set_ps(0.0f, 1.0f, 0.0f, 0.0f);
	col[3] = _mm_set_ps(1.0f, 0.0f, 0.0f, 0.0f);
}

Vector4 Matrix4x4::operator*(const Vector4& v) const noexcept {
	auto x = _mm_set1_ps(v.x);
	auto y = _mm_set1_ps(v.y);
	auto z = _mm_set1_ps(v.z);
	auto w = _mm_set1_ps(v.w);

	auto r = _mm_mul_ps(x, col[0]);
	r = _mm_fmadd_ps(y, col[1], r);
	r = _mm_fmadd_ps(z, col[2], r);
	r = _mm_fmadd_ps(w, col[3], r);

	return Vector4(r);
}

Matrix4x4 Matrix4x4::operator*(const Matrix4x4& other) const noexcept {
	Matrix4x4 m;
	for (int i = 0; i < 4; ++i) {
		m.col[i] = (*this * other.col[i]).simd;
	}
	return m;
}

Matrix4x4 Matrix4x4::Translation(float x, float y, float z) noexcept {
	Matrix4x4 m;
	m.col[3] = _mm_set_ps(1.0f, z, y, x);
	return m;
}

Matrix4x4 Matrix4x4::RotationY(float rad) noexcept {
	float s = std::sin(rad);
	float c = std::cos(rad);

	Matrix4x4 m;
	m.col[0] = _mm_set_ps(0.0f, -s, 0.0f, c);
	m.col[2] = _mm_set_ps(0.0f, c, 0.0f, s);
	return m;
}

Matrix4x4 Matrix4x4::LookAt(const Vector4& eye, const Vector4& focus, const Vector4& up) noexcept {
	auto w = (focus - eye).Normalized();
	auto u = up.Cross(w).Normalized();
	auto v = w.Cross(u);

	Matrix4x4 m;
	m.col[0] = _mm_set_ps(0.0f, w.x, v.x, u.x);
	m.col[1] = _mm_set_ps(0.0f, w.y, v.y, u.y);
	m.col[2] = _mm_set_ps(0.0f, w.z, v.z, u.z);
	m.col[3] = _mm_set_ps(1.0f, -w.Dot(eye), -v.Dot(eye), -u.Dot(eye));
	return m;
}

Matrix4x4 Matrix4x4::Perspective(float fovRad, float aspect, float nearZ, float farZ) noexcept {
	float k = 1.0f / std::tan(fovRad * 0.5f);

	Matrix4x4 m;
	m.col[0] = _mm_set_ps(0.0f, 0.0f, 0.0f, k / aspect);
	m.col[1] = _mm_set_ps(0.0f, 0.0f, k, 0.0f);
	m.col[2] = _mm_set_ps(1.0f, farZ / (farZ - nearZ), 0.0f, 0.0f);
	m.col[3] = _mm_set_ps(0.0f, -(farZ * nearZ) / (farZ - nearZ), 0.0f, 0.0f);
	return m;
}