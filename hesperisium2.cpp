// i recreated the orbiting icon payload from Hesperium2.exe, made by N17Pro3426

#include <windows.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

int main()
{
    HICON hIcon = LoadIcon(NULL, IDI_ERROR);

    double radius = 15.0;
    float angle = 0.0f;

    while (true)
    {
        HDC hdc = GetDC(NULL);

        if (!hdc)
        {
            Sleep(10);
            continue;
        }

        POINT cursor;
        GetCursorPos(&cursor);

        int x = (int)(sin(angle) * radius);
        int y = (int)(cos(angle) * radius);

        DrawIcon(hdc, cursor.x + x - 16, cursor.y + y - 16, hIcon);

        angle = fmod(angle + 0.1f, 2.0f * M_PI);

        ReleaseDC(NULL, hdc);
        Sleep(15);
    }

    return 0;
}
