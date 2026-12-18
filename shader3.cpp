// this rgbquad is better than salinewin rgbquads

#include <windows.h>

typedef union
{
	struct _RGBQUAD
	{
		BYTE r;
		BYTE g;
		BYTE b;

		BYTE reserved;
	};

	COLORREF rgb;
	_RGBQUAD quad;
} RGBQUAD_t, * PRGBQUAD_t;

int w = GetSystemMetrics(SM_CXSCREEN);
int h = GetSystemMetrics(SM_CYSCREEN);

int main()
{
	HDC hdc = GetDC(0);
	HDC dcCopy = CreateCompatibleDC(hdc);

	BITMAPINFO bmi = { 0 };
	PRGBQUAD_t rgbScreen = { 0 };
	bmi.bmiHeader.biSize = sizeof(BITMAPINFO);
	bmi.bmiHeader.biBitCount = 32;
	bmi.bmiHeader.biPlanes = 1;
	bmi.bmiHeader.biWidth = w;
	bmi.bmiHeader.biHeight = h;
	HBITMAP hbit = CreateDIBSection(hdc, &bmi, NULL, (void**)&rgbScreen, NULL, NULL);
	SelectObject(dcCopy, hbit);

	while (true)
	{
		hdc = GetDC(0);
		BitBlt(dcCopy, 0, 0, w, h, hdc, 0, 0, SRCCOPY);

		for (INT i = 0; i < w * h; i++)
		{
			INT x = i % w, y = i / w;

			rgbScreen[i].quad.r += 50.f;
			rgbScreen[i].quad.g -= 50.f;
			rgbScreen[i].quad.b += 50.f;
		}

		BitBlt(hdc, 0, 0, w, h, dcCopy, 0, 0, SRCCOPY);
		ReleaseDC(NULL, hdc);
		DeleteDC(hdc);

		Sleep(1);
	}
}
