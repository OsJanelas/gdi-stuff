// checks
#include <windows.h>
#include <math.h>

typedef struct _RGBQUAD_t
{
    BYTE b;
    BYTE g;
    BYTE r;
    BYTE Reserved;
} RGBQUAD_t, * PRGBQUAD_t;

int main()
{
    int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);

    HDC hdc = GetDC(NULL);
    HDC dcCopy = CreateCompatibleDC(hdc);

    BITMAPINFO bmi = { 0 };
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = w;
    bmi.bmiHeader.biHeight = -h;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;

    PRGBQUAD_t rgbquad = nullptr;
    HBITMAP hbmDst = CreateDIBSection(hdc, &bmi, DIB_RGB_COLORS, (void**)&rgbquad, NULL, 0);
    SelectObject(dcCopy, hbmDst);

    PRGBQUAD_t rgbsrc =
    (PRGBQUAD_t)VirtualAlloc(NULL, w * h * sizeof(RGBQUAD_t), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);

    int timeShift = 0;
    const int checkSize = 32;
    const float alpha = 0.5f;

    while (1)
    {
        BitBlt(dcCopy, 0, 0, w, h, hdc, 0, 0, SRCCOPY);
        timeShift += 2;

        for (int y = 0; y < h; y += 2)
        {
            for (int x = 0; x < w; x += 2)
            {
                int checkX = (x + timeShift) / checkSize;
                int checkY = (y + timeShift) / checkSize;

                bool isWhite = (checkX + checkY) % 2 == 0;
                BYTE targetBW = isWhite ? 255 : 0;

                for (int by = 0; by < 2; by++)
                {
                    for (int bx = 0; bx < 2; bx++)
                    {
                        int targetX = x + bx;
                        int targetY = y + by;

                        if (targetX < w && targetY < h)
                        {
                            int idx = targetY * w + targetX;

                            rgbquad[idx].r += (BYTE)(targetBW * alpha + rgbquad[idx].r * (1.0f - alpha));
                            rgbquad[idx].g += (BYTE)(targetBW * alpha + rgbquad[idx].g * (1.0f - alpha));
                            rgbquad[idx].b += (BYTE)(targetBW * alpha + rgbquad[idx].b * (1.0f - alpha));
                        }
                    }
                }
            }
        }

        BitBlt(hdc, 0, 0, w, h, dcCopy, 0, 0, SRCCOPY);
        Sleep(10);
    }

    VirtualFree(rgbsrc, 0, MEM_RELEASE);
    DeleteObject(hbmDst);
    DeleteDC(dcCopy);
    ReleaseDC(0, hdc);

    return 0;
}
