#pragma once
#include <windows.h>
#include <d2d1.h>        // Загуглить: "d2d1.h header Microsoft Learn" — главный заголовок Direct2D
#include <wrl/client.h>  // Загуглить: "Microsoft::WRL::ComPtr" — умные указатели для видеокарты

using Microsoft::WRL::ComPtr;

class Render {
private:
	// Загуглить: "ID2D1Factory interface" — главный объект-фабрика, с которого начинается Direct2D
	ComPtr<ID2D1Factory> factory = nullptr;

	// Загуглить: "ID2D1HwndRenderTarget interface" — холст видеокарты, привязанный к окну (HWND)
	ComPtr<ID2D1HwndRenderTarget> renderTarget = nullptr;

	// Загуглить: "ID2D1SolidColorBrush interface" — однотонная кисть для заливки фигур
	ComPtr<ID2D1SolidColorBrush> brush = nullptr;

public:
	// Подготовка видеокарты (вызывается один раз при создании виджета)
	bool Init(HWND hwnd)
	{
		// Загуглить: "D2D1CreateFactory function" — создание фабрики (SINGLE_THREADED = работаем в одном потоке)
		HRESULT hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, factory.GetAddressOf());
		if (FAILED(hr)) return false;

		// Загуглить: "GetClientRect function winuser.h" — узнаем точную ширину и высоту внутренней части окна
		RECT rc;
		GetClientRect(hwnd, &rc);
		D2D1_SIZE_U size = D2D1::SizeU(rc.right - rc.left, rc.bottom - rc.top);

		// Загуглить: "ID2D1Factory::CreateHwndRenderTarget" — связываем холст Direct2D с нашим окном hwnd
		hr = factory->CreateHwndRenderTarget(
			D2D1::RenderTargetProperties(),
			D2D1::HwndRenderTargetProperties(hwnd, size),
			renderTarget.GetAddressOf()
		);
		if (FAILED(hr)) return false;

		// Загуглить: "ID2D1RenderTarget::CreateSolidColorBrush" — создаем кисть (R, G, B, Alpha от 0.0 до 1.0)
		hr = renderTarget->CreateSolidColorBrush(
			D2D1::ColorF(0.15f, 0.18f, 0.28f, 1.0f),
			brush.GetAddressOf()
		);
		return SUCCEEDED(hr);
	}

	// Отрисовка одного кадра (вызывается внутри WM_PAINT)
	void Draw()
	{
		if (!renderTarget) return;

		// Загуглить: "ID2D1RenderTarget::BeginDraw" — открываем сцену для рисования на видеокарте
		renderTarget->BeginDraw();

		// Загуглить: "ID2D1RenderTarget::Clear" — заливаем весь фон темным цветом
		renderTarget->Clear(D2D1::ColorF(0.08f, 0.09f, 0.12f, 1.0f));

		// Загуглить: "D2D1_ROUNDED_RECT structure" — задаем координаты и радиус скругления углов (20 пикселей)
		D2D1_SIZE_F size = renderTarget->GetSize();
		D2D1_ROUNDED_RECT roundedRect = D2D1::RoundedRect(
			D2D1::RectF(10.0f, 10.0f, size.width - 10.0f, size.height - 10.0f),
			20.0f, 20.0f
		);

		// Загуглить: "ID2D1RenderTarget::FillRoundedRectangle" — рисуем закрашенный скругленный прямоугольник
		renderTarget->FillRoundedRectangle(roundedRect, brush.Get());

		// Загуглить: "ID2D1RenderTarget::EndDraw" — закрываем сцену и отправляем кадр на экран
		renderTarget->EndDraw();
	}
};
