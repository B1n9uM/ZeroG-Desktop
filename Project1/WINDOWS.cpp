#ifndef UNICODE
#define UNICODE
#endif 

#include <windows.h>
#include <windowsx.h>

#include <cstdio>
#include <iostream>

#pragma comment(lib, "d2d1.lib")



LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow){
	

	AllocConsole(); 
	FILE* fDummy; 
	freopen_s(&fDummy, "CONOUT$", "w", stdout); 

	// Register the window class.
	const wchar_t CLASS_NAME[] = L"Sample Window Class";

	WNDCLASS wc = {};

	wc.lpfnWndProc = WindowProc;
	wc.hInstance = hInstance;
	wc.lpszClassName = CLASS_NAME;
	wc.hCursor = LoadCursor(NULL, IDC_ARROW); 


	RegisterClass(&wc); 

	HWND hwnd = CreateWindowEx(
		WS_EX_TOOLWINDOW,
		CLASS_NAME,
		L"Widnow exe",
		WS_POPUP,

		300, 300, 250, 250,

		NULL,
		NULL,
		hInstance,
		NULL
	);

	if (hwnd == NULL) { return 0; }
	ShowWindow(hwnd, nCmdShow);

	MSG msg = { };
	while (GetMessage(&msg, NULL, 0, 0) > 0)
	{
		TranslateMessage(&msg); 
		DispatchMessage(&msg); 
	}

	return 0; 
}
	
class MOUSEXY
{
private:
	int x; 
	int y;

public:
	MOUSEXY(LPARAM lParam) {
		x = GET_X_LPARAM(lParam);
		y = GET_Y_LPARAM(lParam);

		std::cout << x << "," << y << std::endl;
	};

};

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{

	switch (uMsg)
	{
	case WM_DESTROY:
		PostQuitMessage(0);
		return 0;

	case WM_PAINT:
	{
		PAINTSTRUCT ps;

		HDC hdc = BeginPaint(hwnd, &ps);
		FillRect(hdc, &ps.rcPaint, (HBRUSH)(COLOR_WINDOW + 1));
		EndPaint(hwnd, &ps);
		return 0;

	}



	case WM_KEYDOWN:
	{
		if (wParam == VK_ESCAPE) { DestroyWindow(hwnd); }
		return 0; 
	}
	case WM_NCHITTEST:
	{
		return HTCAPTION;
	}

	case WM_MOUSEMOVE:
	{
		MOUSEXY mouse(lParam);
		return 0; 
	}
	}

 
	return DefWindowProc(hwnd, uMsg, wParam, lParam);
}