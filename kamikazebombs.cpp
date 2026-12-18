// not the same, but is similar

#include <windows.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846f
#endif

COLORREF HslToRgb(float h, float s, float l)
{
    float c = (1.0f - fabsf(2.0f * l - 1.0f)) * s;
    float x = c * (1.0f - fabsf(fmodf(h / 60.0f, 2.0f) - 1.0f));
    float m = l - c * 0.5f;

    float r1 = 0, g1 = 0, b1 = 0;
    if (h < 60.0f) { r1 = c; g1 = x; b1 = 0; }
    else if (h < 120.0f) { r1 = x; g1 = c; b1 = 0; }
    else if (h < 180.0f) { r1 = 0; g1 = c; b1 = x; }
    else if (h < 240.0f) { r1 = 0; g1 = x; b1 = c; }
    else if (h < 300.0f) { r1 = x; g1 = 0; b1 = c; }
    else { r1 = c; g1 = 0; b1 = x; }

    BYTE r = (BYTE)((r1 + m) * 255.0f);
    BYTE g = (BYTE)((g1 + m) * 255.0f);
    BYTE b = (BYTE)((b1 + m) * 255.0f);

    return RGB(r, g, b);
}

int main()
{
    int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);

    float maxRadius = sqrtf((float)(w * w + h * h));

    int bombX = rand() % w;
    int bombY = rand() % h;

    float currentRadius = 10.0f;
    float hue = (float)(rand() % 360);

    while (true)
    {
        HDC hdc = GetDC(NULL);

        if (!hdc)
        {
            Sleep(10);
            continue;
        }

        int numPieces = (int)(currentRadius * 0.28f);
        if (numPieces < 16) numPieces = 16;
        if (numPieces > 120) numPieces = 120;

        int blockSize = 200 + (int)(currentRadius * 0.04f);

        COLORREF hslColor = HslToRgb(fmodf(hue, 360.0f), 1.0f, 0.5f);
        HBRUSH hBrush = CreateSolidBrush(hslColor);
        HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);

        for (int i = 0; i < numPieces; i++)
        {
            float angle = (float)i * (2.0f * (float)M_PI / (float)numPieces);

            int dstX = (bombX + (int)(cosf(angle) * currentRadius) - blockSize / 2) + rand() % 5;
            int dstY = (bombY + (int)(sinf(angle) * currentRadius) - blockSize / 2) + rand() % 5;

            int srcX = dstX - (int)(cosf(angle) * 2.0f) + rand() % 5;
            int srcY = dstY - (int)(sinf(angle) * 2.0f) + rand() % 5;

            BitBlt
            (
                hdc,
                dstX + rand() % 2, dstY + rand() % 2,
                blockSize, blockSize,
                hdc,
                srcX + rand() % 2, srcY + rand() % 2,
                0x987654
            );
        }

        SelectObject(hdc, hOldBrush);
        DeleteObject(hBrush);
        ReleaseDC(NULL, hdc);

        currentRadius += 28.0f;
        hue += 6.0f;

        if (currentRadius >= maxRadius)
        {
            currentRadius = 10.0f;

            int corner = rand() % 5;
            if (corner == 0) { bombX = rand() % (w / 4);         bombY = rand() % (h / 4); }
            else if (corner == 1) { bombX = w - (rand() % (w / 4));   bombY = rand() % (h / 4); }
            else if (corner == 2) { bombX = rand() % (w / 4);         bombY = h - (rand() % (h / 4)); }
            else if (corner == 3) { bombX = w - (rand() % (w / 4));   bombY = h - (rand() % (h / 4)); }
            else { bombX = rand() % w;               bombY = rand() % h; }

            hue = (float)(rand() % 360);
            RedrawWindow(0, 0, 0, 133);
        }

        Sleep(10);
    }

    return 0;
}
