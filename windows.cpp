#include "windows.hpp"

WinApiException::WinApiException(std::wstring_view msg, int err) noexcept
	: m_msg(msg) {
	LPWSTR errMsg = nullptr;
	
	if (FormatMessageW(
		FORMAT_MESSAGE_IGNORE_INSERTS |
		FORMAT_MESSAGE_ALLOCATE_BUFFER |
		FORMAT_MESSAGE_FROM_SYSTEM,
		nullptr, 
		err,
		MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
		(LPWSTR)&errMsg,
		0,
		nullptr
	)) {
		m_msg.append(L": ");
		m_msg.append(errMsg);
	}
	else {
		m_msg.append(L"error code: ");
		m_msg.append(std::to_wstring(err));
	}
}

const wchar_t* WinApiException::wWhat() const noexcept {
	return m_msg.c_str();
}

Window::Window(HINSTANCE hInst, int cmdShow, std::wstring_view title, int width, int height) 
	: m_hInst(hInst), m_width(width), m_height(height) {
	WNDCLASSEX wcx{};
	wcx.cbSize = sizeof(wcx);
	wcx.lpfnWndProc = s_WndProc;
	wcx.lpszClassName = m_className.c_str();
	wcx.hCursor = LoadCursorW(nullptr, IDC_ARROW);
	wcx.hInstance = m_hInst;

	if (!(m_atom = RegisterClassExW(&wcx))) 
		throw WinApiException(L"RegisterClassExW Error", GetLastError());

	m_hWnd = CreateWindowExW(
		0,
		MAKEINTATOM(m_atom), title.data(),
		WS_OVERLAPPEDWINDOW ^ WS_THICKFRAME ^ WS_MAXIMIZEBOX,
		CW_USEDEFAULT, CW_USEDEFAULT,
		m_width, m_height,
		nullptr,
		nullptr,
		m_hInst,
		this
	);

	if (!m_hWnd) 
		throw WinApiException(L"CreateWindowEx Error", GetLastError());

	ShowWindow(m_hWnd, cmdShow);

	if (!(m_hDC = GetDC(m_hWnd))) 
		throw WinApiException(L"GetDC Error", GetLastError());

	if (!(m_hBackDC = CreateCompatibleDC(m_hDC))) 
		throw WinApiException(L"CreateCompatibleDC Error", GetLastError());

	BITMAPINFO bmi{};
	bmi.bmiHeader.biSize = sizeof(bmi.bmiHeader);
	bmi.bmiHeader.biWidth = m_width;
	bmi.bmiHeader.biHeight = -m_height;
	bmi.bmiHeader.biBitCount = 32;
	bmi.bmiHeader.biPlanes = 1;
	bmi.bmiHeader.biCompression = BI_RGB;

	m_hBackBI = CreateDIBSection(
		m_hBackDC,
		&bmi,
		DIB_RGB_COLORS,
		std::bit_cast<void**>(&m_buffer),
		nullptr, 0
	);

	if (!m_hBackBI) 
		throw WinApiException(L"CreateDIBSection Error", GetLastError());

	m_hOldBI = static_cast<HBITMAP>(SelectObject(m_hBackDC, m_hBackBI));
}

Window::~Window() noexcept {
	if (m_hBackDC && m_hBackBI) {
		m_hBackBI = static_cast<HBITMAP>(SelectObject(m_hBackDC, m_hOldBI));
		DeleteObject(m_hBackBI);
		DeleteDC(m_hBackDC);
	}
	if (m_hWnd && m_hDC) {
		ReleaseDC(m_hWnd, m_hDC);
		DestroyWindow(m_hWnd);
	};
	if (m_atom) UnregisterClassW(MAKEINTATOM(m_atom), m_hInst);
}

bool Window::Update() const noexcept {
	MSG msg{};
	while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
		if (msg.message == WM_QUIT) return false;
		TranslateMessage(&msg);
		DispatchMessageW(&msg);
	}
	return true;
}

void Window::Present() const noexcept {
	BitBlt(
		m_hDC,
		0, 0,
		m_width, m_height,
		m_hBackDC,
		0, 0,
		SRCCOPY
	);
}

uint32_t* Window::GetBuffer() const noexcept {
	return m_buffer;
}

LRESULT CALLBACK Window::s_WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
	if (uMsg == WM_NCCREATE) {
		auto p_create = std::bit_cast<CREATESTRUCT*>(lParam);
		auto p_window = static_cast<Window*>(p_create->lpCreateParams);
		SetWindowLongPtrW(hWnd, GWLP_USERDATA, std::bit_cast<LONG_PTR>(p_window));
	}

	auto p_window = std::bit_cast<Window*>(GetWindowLongPtrW(hWnd, GWLP_USERDATA));
	if (p_window) return p_window->WndProc(hWnd, uMsg, wParam, lParam);
	
	return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

LRESULT Window::WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
	switch (uMsg) {
	case WM_DESTROY:
		PostQuitMessage(0);
		return 0;
	}

	return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}