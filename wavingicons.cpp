// im not skidizer anymore

#include <windows.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define MAX_CRYSTALS 100

struct Crystal
{
    HICON hIcon;
    float x, y;
    float speedX, speedY;
    float angle;
    float rotSpeed;
    float size;
};

int main()
{
    int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);

    WCHAR pathMoricons[MAX_PATH];
    WCHAR pathShell32[MAX_PATH];
    WCHAR pathImageres[MAX_PATH];
    WCHAR pathUser32[MAX_PATH];

    GetSystemDirectoryW(pathMoricons, MAX_PATH);
    GetSystemDirectoryW(pathShell32, MAX_PATH);
    GetSystemDirectoryW(pathImageres, MAX_PATH);
    GetSystemDirectoryW(pathUser32, MAX_PATH);

    wcscat_s(pathMoricons, L"\\moricons.dll");
    wcscat_s(pathShell32, L"\\shell32.dll");
    wcscat_s(pathImageres, L"\\imageres.dll");
    wcscat_s(pathUser32, L"\\user32.dll");

    HICON loadedIcons[256];
    int totalLoaded = 0;

    HMODULE hModules[] =
    {
        LoadLibraryExW(pathMoricons, NULL, LOAD_LIBRARY_AS_DATAFILE),
        LoadLibraryExW(pathShell32, NULL, LOAD_LIBRARY_AS_DATAFILE),
        LoadLibraryExW(pathImageres, NULL, LOAD_LIBRARY_AS_DATAFILE),
        LoadLibraryExW(pathUser32, NULL, LOAD_LIBRARY_AS_DATAFILE)
    };

    for (int m = 0; m < 4; m++)
    {
        if (hModules[m])
        {
            for (int idx = 0; idx < 15; idx++)
            {
                HICON extracted = NULL;

                PrivateExtractIconsW
                (
                    m == 0 ? pathMoricons : (m == 1 ? pathShell32 : (m == 2 ? pathImageres : pathUser32)),
                    idx, 32, 32, &extracted, NULL, 1, 0
                );
                
                if (extracted && totalLoaded < 128)
                {
                    loadedIcons[totalLoaded++] = extracted;
                }
            }

            FreeLibrary(hModules[m]);
        }
    }

    Crystal crystals[MAX_CRYSTALS];

    for (int i = 0; i < MAX_CRYSTALS; i++)
    {
        crystals[i].hIcon = loadedIcons[rand() % totalLoaded];
        crystals[i].x = (float)(rand() % w);
        crystals[i].y = (float)(rand() % h);
        crystals[i].speedX = ((float)(rand() % 10) - 5.0f) * 0.5f;
        crystals[i].speedY = ((float)(rand() % 10) - 5.0f) * 0.5f;
        crystals[i].angle = (float)(rand() % 360);
        crystals[i].rotSpeed = ((float)(rand() % 10) - 5.0f) * 0.05f;
    }

    float t = 0.0f;

    while (true)
    {
        HDC hdc = GetDC(0);

        for (int i = 0; i < MAX_CRYSTALS; i++)
        {
            crystals[i].x += crystals[i].speedX + sinf(t * 0.05f + i) * 1.5f;
            crystals[i].y += crystals[i].speedY + cosf(t * 0.04f + i) * 1.5f;

            if (crystals[i].x < -40) crystals[i].x = (float)w;
            if (crystals[i].x > w + 40) crystals[i].x = 0;
            if (crystals[i].y < -40) crystals[i].y = (float)h;
            if (crystals[i].y > h + 40) crystals[i].y = 0;

            DrawIconEx
            (
                hdc,
                (int)crystals[i].x,
                (int)crystals[i].y,
                crystals[i].hIcon,
                30, 30,
                0, NULL, DI_NORMAL
            );
        }

        ReleaseDC(NULL, hdc);

        t += 0.5f;
        Sleep(15);
    }

    return 0;
}
