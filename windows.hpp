#ifndef WINDOWS_H_
#define WINDOWS_H_

#include <windows.h>

#include <timeapi.h>
#pragma comment(lib, "winmm.lib")

#include <vector>
#include <string>
#include <string_view>
#include <bit>
#include <stdexcept>

class WinApiException : public std::exception {
public:
	explicit WinApiException(std::wstring_view msg, int lastErr) noexcept;

	const wchar_t* wWhat() const noexcept;
private:
	std::wstring m_msg;
};

class Window {
public:
	Window(const Window& other) = delete;
	Window& operator=(const Window& other) = delete;

	Window(Window&& other) = delete;
	Window& operator=(Window&& other) = delete;

	explicit Window(HINSTANCE hInst, int cmdShow, std::wstring_view title, int width, int height);
	~Window() noexcept;

	bool Update() const noexcept;
	void Present() const noexcept;

	uint32_t* GetBuffer() const noexcept;

private:
	const std::wstring m_className = L"Window";
	const int m_width, m_height;

	HINSTANCE m_hInst;
	ATOM m_atom = 0;
	HWND m_hWnd = nullptr;
	HDC m_hDC = nullptr, m_hBackDC = nullptr;
	HBITMAP m_hOldBI, m_hBackBI = nullptr;
	uint32_t* m_buffer = nullptr;

	static LRESULT CALLBACK s_WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
	LRESULT WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
};

#endif