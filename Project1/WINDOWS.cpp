#ifndef UNICODE
#define UNICODE
#endif 

#include <windows.h>
#include <windowsx.h>

#include <cstdio>
#include <iostream>

#include "Direct2D.h"
#pragma comment(lib, "d2d1.lib")


class WidgetWindows {
private:
	HWND hwnd = nullptr; 
	int x, y, width, height;
	Render renderer; 
	
	//Оброботчик 
	LRESULT HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam) {
		switch (uMsg) {
		case WM_DESTROY:
		{
			PostQuitMessage(0); 
			return 0; 
		}
		case WM_PAINT:
		{
			renderer.Draw();

			// Загуглить: "ValidateRect function winuser.h" — говорим Windows, что окно перерисовано и WM_PAINT можно закрыть
			ValidateRect(hwnd, NULL);
			return 0;
		}
		case WM_NCHITTEST:
		{
			return HTCAPTION; 
		}
		case WM_KEYDOWN:
			if (wParam == VK_ESCAPE) { DestroyWindow(hwnd); } return 0;
		}

		return DefWindowProc(hwnd, uMsg, wParam, lParam);

	}

public:
	WidgetWindows(HINSTANCE hInstance, int x, int y, int width, int height) {

		this->x = x; this->y = y;
		this->width = width; this->height = height; 

		const wchar_t CLASS_NAME[] = L"WindowWidget";

		// @isReg для @RegisterClass, чтобы вызывался только один раз 
		static bool isReg = false;
		if (!isReg) {
			WNDCLASS wc = { }; 

			/*
			В @wc.lpfnWndProc тут передаём класс и влючаем превую заготовку 
			*/
			wc.lpfnWndProc = WidgetWindows::StaticWindowProc; 
			wc.hInstance = hInstance; 
			wc.lpszClassName = CLASS_NAME;
			wc.hCursor = LoadCursor(NULL, IDC_ARROW);

			RegisterClass(&wc);
			isReg = true; 
		}

		/*
		Создание окна (WS_EX_TOOLWINDOW) -> Это нужно, чтобы окно скрывалась с быстрого меню
		WS_POPUP этот параметр нужен, чтобы закрыть заголовок и кнопки управления окном. В коде есть бинд я его подпишу с название //close bind 
		this тут вроде нужен чтобы можно было направлять сообщение window на конкретный объект 
		*/

		this->hwnd = CreateWindowEx(
			WS_EX_TOOLWINDOW,
			CLASS_NAME,
			L"Widget",
			WS_POPUP,
			this->x, this->y, this->width, this->height,
			NULL,
			NULL,
			hInstance,
			this
		); 

		if (this->hwnd) {
			renderer.Init(this->hwnd);
		}

	}

	// @Show просто для открытия будущих окон 
	void Show(int nCmdShow) {
		ShowWindow(hwnd, nCmdShow);
	}



	//@StaticWindowProc это просто заготовка, а static тут нужен, чтобы это был объект всего класса, а не одного
	static LRESULT CALLBACK StaticWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
	{

		WidgetWindows* pThis = nullptr; 

		if (uMsg == WM_NCCREATE)
		{
			//Сдесь я просто превращаю конструктор в удобный мне pCreate
			CREATESTRUCT* pCreate = (CREATESTRUCT*) lParam; 

			/*
			pThis и lpCreateParams в классе есть создание окна и когда я обращаюсь к pThis = (WidgetWindows*), то 
			я передаю параметры, которые написаны ниже по типу pThis -> параметр 
			*/
			pThis = (WidgetWindows*)pCreate->lpCreateParams; 

			
			SetWindowLongPtr(hwnd, GWLP_USERDATA, (LONG_PTR)pThis); //Я у нейронки спросил и узнал, что это я выдаю, так сказать кодовое имя, чтобы можно было обращатсья к окну

			/*
			Даже с нейронкой не понял, но вот от неё ответ:
			Строчка в конструкторе this->hwnd = CreateWindowEx(...) сработает только после
			того, как функция CreateWindowEx полностью завершится.

			того, как функция CreateWindowEx полностью завершится.
			сообщения (например, WM_NCCREATE, WM_CREATE). Строчка pThis->hwnd = hwnd;
			сохраняет номер окна в поле класса заранее, чтобы внутри HandleMessage поле
			this->hwnd уже было заполнено с самой первой миллисекунды жизни окна.
			*/
			pThis->hwnd = hwnd; 

		}
		else
		{
			/* 
			Нейронка мне подсказала и я понял, как это работает
			Здесь если говорить короче при наведении или нажатию курсором, то это pThis это передаёт в класс в @CreateWindowsEx
			Это нужно, чтобы программа понимала куда я нажимаю мышкой 
			*/
			pThis = (WidgetWindows*)GetWindowLongPtr(hwnd, GWLP_USERDATA); 
		}

		if (pThis)
		{
			return pThis->HandleMessage(uMsg, wParam, lParam); //Тут передаю данные, чтобы узнать на какое окно я нажал 
		}

		/*
		в microsoft learn почитал, вроде это прям обезательно программа без него не работает
		Просто учту и буду вставлять 
		*/
		return DefWindowProc(hwnd, uMsg, wParam, lParam); 
	}
		
};

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow) {
	WidgetWindows widget1(hInstance, 200, 200, 250, 250);
	WidgetWindows widget2(hInstance, 500, 200, 300, 150);
	WidgetWindows widget3(hInstance, 232, 223, 300, 550);

	widget1.Show(nCmdShow);
	widget2.Show(nCmdShow); 
	widget3.Show(nCmdShow); 

	MSG msg = {};
	while (GetMessage(&msg, NULL, 0, 0) > 0)
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}

	return 0;
}

