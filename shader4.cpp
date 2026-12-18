// i used this rgbquad on DimethylArsenic and Diphenylmethanone, but this code is not pixelated
// i mixed fr4ctalz masher with first Monoxide shader, made by Wipet/Whypet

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

    PRGBQUAD_t prgbDst = nullptr;
    HBITMAP hbmDst = CreateDIBSection(hdc, &bmi, DIB_RGB_COLORS, (void**)&prgbDst, NULL, 0);
    SelectObject(dcCopy, hbmDst);

    PRGBQUAD_t prgbSrc =
    (PRGBQUAD_t)VirtualAlloc(NULL, w * h * sizeof(RGBQUAD_t), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);

    int t = 0;

    while (1)
    {
        BitBlt(dcCopy, 0, 0, w, h, hdc, 0, 0, SRCCOPY);

        int numShifts = 400;

        for (int i = 0; i < numShifts; i++)
        {
            int x = rand() % w;
            int y = rand() % h;
            int dx = (rand() % 3) - 1;
            int dy = (rand() % 3) - 1;
            BitBlt(dcCopy, x + dx, y + dy, w - x, h - y, dcCopy, x, y, SRCCOPY);
        }

        memcpy(prgbSrc, prgbDst, w * h * sizeof(RGBQUAD_t));

        float div = (float)t / 30.0f;
        float a = sinf(div) * 5.0f;
        float b = cosf(div) * 5.0f;

        for (INT y = 0; y < h; y++)
        {
            int v = (y + (int)b) % h;
            if (v < 0) v += h;

            for (INT x = 0; x < w; x++)
            {
                int u = (x + (int)a) % w;
                if (u < 0) u += w;

                RGBQUAD_t rgbDst = prgbSrc[v * w + u];
                RGBQUAD_t rgbSrcPixel = prgbSrc[y * w + x];

                rgbDst.r += ~rgbSrcPixel.r / 32;
                rgbDst.g += ~rgbSrcPixel.g / 32;
                rgbDst.b += ~rgbSrcPixel.b / 32;

                prgbDst[y * w + x] = rgbDst;
            }
        }

        BitBlt(hdc, 0, 0, w, h, dcCopy, 0, 0, SRCCOPY);

        t++;
        Sleep(10);
    }

    VirtualFree(prgbSrc, 0, MEM_RELEASE);
    DeleteObject(hbmDst);
    DeleteDC(dcCopy);
    ReleaseDC(0, hdc);

    return 0;
}
