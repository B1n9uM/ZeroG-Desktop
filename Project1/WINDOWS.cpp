#ifndef UNICODE
#define UNICODE
#endif 

#include <windows.h>
#include <windowsx.h>

#include <cstdio>
#include <iostream>

#pragma comment(lib, "d2d1.lib")


class WidgetWindows {
private:
	HWND hwnd = nullptr; 
	int x, y, width, height; 

	/*
	@StaticWindowProc это просто заготовка, а static тут нужен, чтобы это был объект всего класса, а не одного 
	@HandleMessage это просто заготовка
	*/
	static LRESULT CALLBACK StaticWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam); 
	LRESULT HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam); 

public:
	WidgetWindows(HINSTANCE hInstance, int x, int y, int width, int height) {

		this->x = x; this->y = y;
		this->width = width; this->height = height; 

		const wchar_t CLASS_NAME[] = L"WindowWidget";

		// @isReg для @RegisterClass, чтобы вызывался несколько раз 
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

	}

	// @Show просто для открытия будущих окон 
	void Show(int nCmdShow) {
		ShowWindow(hwnd, nCmdShow);
	}

	/*
	Вот тут идёт капздец. Я пока сам не понимаю, как работает это фигня,
	а особенно параметры по типу @CREATESRUCT и pThis, но как-то сделал
	Потом изучить эту тему нужно 
	*/
	static LRESULT CALLBACK StaticWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
	{
		WidgetWindows* pThis = nullptr; 

		if (uMsg == WM_NCCREATE)
		{
			CREATESTRUCT* pCreate = (CREATESTRUCT*) lParam; 
			pThis = (WidgetWindows*)pCreate->lpCreateParams; //Я не понимаю зачем здесь обращатсья к @lpCreatePArams

			SetWindowLongPtr(hwnd, GWLP_USERDATA, (LONG_PTR)pThis); //Вот это вроде мы просто перидаём каждому окну данные. Это пипец, как тяжело скоструировать 
			pThis->hwnd = hwnd; //Для смены приорететного окна (Вроде)

		}
		else
		{
			pThis = (WidgetWindows*)GetWindowLongPtr(hwnd, GWLP_USERDATA); //Я вообще не понимаю, как это работает (Потом изучить)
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

