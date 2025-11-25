#include "wtaPoint.hpp"

#include <array>
#include <string>

LRESULT CALLBACK WindowProc(HWND, UINT, WPARAM, LPARAM);
void DrawAxesAndGrid(HDC, const wta::iPoint_t&, LONG);
void DrawPascalSnail(HDC, const wta::iPoint_t&, LONG);

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int nCmdShow)
{
	const WNDCLASSEXW wc
	{
		.cbSize{sizeof(WNDCLASSEXW)},
		.style{CS_HREDRAW | CS_VREDRAW},
		.lpfnWndProc{WindowProc},
		.cbClsExtra{},
		.cbWndExtra{},
		.hInstance{hInstance},
		.hIcon{LoadIconW(nullptr, IDI_APPLICATION)},
		.hCursor{LoadCursorW(nullptr, IDC_ARROW)},
		.hbrBackground{static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH))},
		.lpszMenuName{nullptr},
		.lpszClassName{L"PascalSnailClass"},
		.hIconSm{nullptr}
	};

	if(!RegisterClassExW(&wc))
	{
		return EXIT_FAILURE;
	}

	const wta::iPoint_t dimensions(800, 600);
	auto hwnd(CreateWindowExW(0, wc.lpszClassName, L"Pascal Snail", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
		dimensions.getx(), dimensions.gety(), nullptr, nullptr, hInstance, nullptr));

	if(!hwnd)
	{
		return EXIT_FAILURE;
	}

	ShowWindow(hwnd, nCmdShow);
	UpdateWindow(hwnd);

	MSG msg{};

	while(GetMessageW(&msg, nullptr, 0, 0))
	{
		TranslateMessage(&msg);
		DispatchMessageW(&msg);
	}

	return static_cast<int>(msg.wParam);
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch(uMsg)
	{
	case WM_DESTROY:
		PostQuitMessage(0);
		break;

	case WM_KEYDOWN:
		if(wParam == VK_ESCAPE)
		{
			PostMessageW(hwnd, WM_CLOSE, wParam, lParam);
		}
		break;

	case WM_PAINT:
	{
		PAINTSTRUCT ps{};
		auto hdc(BeginPaint(hwnd, &ps));

		RECT rc{};
		GetClientRect(hwnd, &rc);

		const wta::iPoint_t LeftTop(rc.left, rc.top);
		const wta::iPoint_t RightBottom(rc.right, rc.bottom);
		const auto dimensions(RightBottom - LeftTop);
		const auto size(std::lround(dimensions.min() / 8.));

		DrawAxesAndGrid(hdc, dimensions, size);
		DrawPascalSnail(hdc, dimensions, size);
		EndPaint(hwnd, &ps);
		break;
	}

	case WM_SIZE:
		InvalidateRect(hwnd, nullptr, TRUE);
		break;

	default:
		return DefWindowProcW(hwnd, uMsg, wParam, lParam);
	}

	return 0;
}

void DrawAxesAndGrid(HDC hdc, const wta::iPoint_t& dimensions, LONG baseScale)
{
	const auto center(dimensions / 2);
	auto pen(CreatePen(PS_SOLID, 1, RGB(50, 50, 50)));
	auto oldPen(SelectObject(hdc, pen));

	for(auto x(center.getx()); x < dimensions.getx(); x += baseScale)
	{
		MoveToEx(hdc, x, 0, nullptr);
		LineTo(hdc, x, dimensions.gety());
	}

	for(auto x(center.getx()); x > 0; x -= baseScale)
	{
		MoveToEx(hdc, x, 0, nullptr);
		LineTo(hdc, x, dimensions.gety());
	}

	for(auto y(center.gety()); y < dimensions.gety(); y += baseScale)
	{
		MoveToEx(hdc, 0, y, nullptr);
		LineTo(hdc, dimensions.getx(), y);
	}

	for(auto y(center.gety()); y > 0; y -= baseScale)
	{
		MoveToEx(hdc, 0, y, nullptr);
		LineTo(hdc, dimensions.getx(), y);
	}

	SelectObject(hdc, oldPen);
	DeleteObject(pen);
	pen = CreatePen(PS_SOLID, 2, wta::WHITE);
	oldPen = SelectObject(hdc, pen);
	MoveToEx(hdc, 0, center.gety(), nullptr);
	LineTo(hdc, dimensions.getx(), center.gety());
	MoveToEx(hdc, center.getx(), 0, nullptr);
	LineTo(hdc, center.getx(), dimensions.gety());

	const std::array arrowX
	{
		POINT{dimensions.getx() - 10, center.gety() - 5},
		POINT{dimensions.getx(), center.gety()},
		POINT{dimensions.getx() - 10, center.gety() + 5}
	};

	Polygon(hdc, arrowX.data(), static_cast<int>(arrowX.size()));

	const std::array arrowY
	{
		POINT{center.getx() - 5, 10},
		POINT{center.getx(), 0},
		POINT{center.getx() + 5, 10}
	};

	Polygon(hdc, arrowY.data(), static_cast<int>(arrowY.size()));
	SelectObject(hdc, oldPen);
	DeleteObject(pen);
	SetTextColor(hdc, wta::WHITE);
	SetBkMode(hdc, TRANSPARENT);

	const auto unitCount(dimensions.getx() / baseScale);

	for(auto i(-unitCount); i <= unitCount; ++i)
	{
		if(!i)
		{
			continue;
		}

		const auto x(center.getx() + i * baseScale);
		const auto label(std::to_wstring(i));
		TextOutW(hdc, x + 2, center.gety() + 2, label.c_str(), static_cast<int>(label.length()));
	}

	const auto unitCountY(dimensions.gety() / baseScale);

	for(auto i(-unitCountY); i <= unitCountY; ++i)
	{
		if(!i)
		{
			continue;
		}

		const auto y(center.gety() - i * baseScale);
		const auto label(std::to_wstring(i));
		TextOutW(hdc, center.getx() + 5, y + 2, label.c_str(), static_cast<int>(label.length()));
	}

	const std::wstring sx(L"X");
	TextOutW(hdc, dimensions.getx() - 30, center.gety() + 10, sx.c_str(), static_cast<int>(sx.size()));
	const std::wstring sy(L"Y");
	TextOutW(hdc, center.getx() + 15, 10, sy.c_str(), static_cast<int>(sy.size()));
}

void DrawPascalSnail(HDC hdc, const wta::iPoint_t& dimensions, LONG baseScale)
{
	auto pen(CreatePen(PS_SOLID, 2, wta::RED));
	auto oldPen(SelectObject(hdc, pen));
	const auto center(dimensions / 2);
	constexpr auto a(1.0);
	constexpr auto b(1.5);
	constexpr auto maxTheta(2 * std::numbers::pi);
	constexpr auto step(1.e-2);
	auto first(true);

	for(double theta{}; theta <= maxTheta + step; theta += step)
	{
		const wta::Point_t fnTheta(std::cos(theta), std::sin(theta));
		const auto r(a + b * fnTheta.getx());
		auto pc(fnTheta);
		pc *= r;
		pc.sety(-pc.gety());
		pc *= baseScale;
		pc += center;
		const auto pp(pc.getPOINT());

		if(first)
		{
			first = false;
			MoveToEx(hdc, pp.x, pp.y, nullptr);
		}
		else
		{
			LineTo(hdc, pp.x, pp.y);
		}
	}

	SelectObject(hdc, oldPen);
	DeleteObject(pen);
}
