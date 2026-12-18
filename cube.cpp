// this code was used in DichloroDiphenylDichloroethylene, a malware inspired on DichloroDiphenylTrichloroethane, made by Mist

#include <Windows.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

struct Point3D
{
    float x, y, z;
};

struct Cube3D
{
    float x, y;
    float vx, vy;
    float rotX, rotY, rotZ;
    float vRotX, vRotY, vRotZ;
    float size;
    float colorShift;
};

Point3D cubeVertices[8] =
{
    { -1.0f, -1.0f, -1.0f }, // 0
    { 1.0f, -1.0f, -1.0f }, // 1
    { 1.0f,  1.0f, -1.0f }, // 2
    { -1.0f,  1.0f, -1.0f }, // 3
    { -1.0f, -1.0f,  1.0f }, // 4
    { 1.0f, -1.0f,  1.0f }, // 5
    { 1.0f,  1.0f,  1.0f }, // 6
    { -1.0f,  1.0f,  1.0f }  // 7
};

int cubeFaces[6][4] =
{
    { 0, 1, 2, 3 },
    { 5, 4, 7, 6 },
    { 4, 0, 3, 7 },
    { 1, 5, 6, 2 },
    { 4, 5, 1, 0 },
    { 3, 2, 6, 7 }
};

void Draw3DCube(HDC hdc, Cube3D& cube)
{
    Point3D rotated[8];
    POINT projected[8];

    float cx = cosf(cube.rotX), sx = sinf(cube.rotX);
    float cy = cosf(cube.rotY), sy = sinf(cube.rotY);
    float cz = cosf(cube.rotZ), sz = sinf(cube.rotZ);

    for (int i = 0; i < 8; i++)
    {
        float x = cubeVertices[i].x * cube.size;
        float y = cubeVertices[i].y * cube.size;
        float z = cubeVertices[i].z * cube.size;

        float x1 = x * cy + z * sy;
        float y1 = y;
        float z1 = -x * sy + z * cy;

        float x2 = x1;
        float y2 = y1 * cx - z1 * sx;
        float z2 = y1 * sx + z1 * cx;

        float x3 = x2 * cz - y2 * sz;
        float y3 = x2 * sz + y2 * cz;
        float z3 = z2;

        rotated[i] = { x3, y3, z3 };

        float fov = 350.0f;
        float factor = fov / (fov + z3 + 150.0f);

        projected[i].x = (LONG)(cube.x + x3 * factor);
        projected[i].y = (LONG)(cube.y + y3 * factor);
    }

    int faceOrder[6] = { 0, 1, 2, 3, 4, 5 };
    float faceDepth[6];

    for (int f = 0; f < 6; f++)
    {
        faceDepth[f] = (rotated[cubeFaces[f][0]].z +
        rotated[cubeFaces[f][1]].z +
        rotated[cubeFaces[f][2]].z +
        rotated[cubeFaces[f][3]].z) * 0.25f;
    }

    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5 - i; j++)
        {
            if (faceDepth[faceOrder[j]] < faceDepth[faceOrder[j + 1]])
            {
                int tmp = faceOrder[j];
                faceOrder[j] = faceOrder[j + 1];
                faceOrder[j + 1] = tmp;
            }
        }
    }

    HPEN hNullPen = (HPEN)GetStockObject(NULL_PEN);
    HPEN hOldPen = (HPEN)SelectObject(hdc, hNullPen);

    for (int i = 0; i < 6; i++)
    {
        int f = faceOrder[i];
        POINT pts[4];

        for (int v = 0; v < 4; v++)
        {
            pts[v] = projected[cubeFaces[f][v]];
        }

        float light = 0.65f + 0.35f * (-faceDepth[f] / cube.size);
        if (light < 0.35f) light = 0.35f;
        if (light > 1.0f) light = 1.0f;

        float phase = cube.colorShift + f * 1.047f;
        int r = (int)((128 + 127 * sinf(phase)) * light);
        int g = (int)((128 + 127 * sinf(phase + 2.094f)) * light);
        int b = (int)((128 + 127 * sinf(phase + 4.188f)) * light);

        HBRUSH hBrush = CreateSolidBrush(RGB(r, g, b));
        HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);

        Polygon(hdc, pts, 4);

        SelectObject(hdc, hOldBrush);
        DeleteObject(hBrush);
    }

    SelectObject(hdc, hOldPen);
}

int main()
{
    int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);

    Cube3D cube =
    {
        (float)(w / 2), (float)(h / 2),
        5.0f, 4.2f,
        0.0f, 0.0f, 0.0f,
        0.035f, 0.045f, 0.02f,
        65.0f, 0.0f
    };

    float collisionMargin = cube.size * 1.35f;

    while (true)
    {
        HDC hdc = GetDC(NULL);

        cube.rotX += cube.vRotX;
        cube.rotY += cube.vRotY;
        cube.rotZ += cube.vRotZ;

        cube.x += cube.vx;
        cube.y += cube.vy;

        bool bounced = false;

        if (cube.x - collisionMargin <= 0)
        {
            cube.x = collisionMargin;
            cube.vx = -cube.vx;
            bounced = true;
        }

        if (cube.x + collisionMargin >= w)
        {
            cube.x = w - collisionMargin;
            cube.vx = -cube.vx;
            bounced = true;
        }

        if (cube.y - collisionMargin <= 0)
        {
            cube.y = collisionMargin;
            cube.vy = -cube.vy;
            bounced = true;
        }

        if (cube.y + collisionMargin >= h)
        {
            cube.y = h - collisionMargin;
            cube.vy = -cube.vy;
            bounced = true;
        }

        if (bounced)
        {
            cube.colorShift += 1.2f;
        }

        Draw3DCube(hdc, cube);

        ReleaseDC(NULL, hdc);
        Sleep(15);
    }

    return 0;
}
