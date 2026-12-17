#include <windows.h>
#include <iostream>
#include <cmath>
#include <cstdio>
#include <cstring>
#define W 800
#define H 600
double xmin = -10.0, xmax = 10.0;
double ymin = -5.0, ymax = 5.0;
double init_xmin, init_xmax, init_ymin, init_ymax;
//-lgdi32
double func(double x) {
    return cbrt((x + 2.0) * (x + 2.0)) - cbrt((x - 2.0) * (x - 2.0));
}
bool isDefined(double x) {
    return !std::isnan(func(x)) && !std::isinf(func(x));
}
int ScreenX(double x) {
    return (int)((x - xmin) / (xmax - xmin) * W);
}
int ScreenY(double y) {
    return (int)(H - (y - ymin) / (ymax - ymin) * H);
}
void AutoScaleY() {
    double step = (xmax - xmin) / W;
    bool first = true;
    for (double x = xmin; x <= xmax; x += step) {
        if (isDefined(x)) {
            double y = func(x);
            if (first) {
                ymin = ymax = y;
                first = false;
            } else {
                if (y < ymin) ymin = y;
                if (y > ymax) ymax = y;
            }
        }
    }
    double margin = (ymax - ymin) * 0.1;
    if (margin == 0) margin = 1.0;
    ymin -= margin;
    ymax += margin;
}
double CalcTickStep(double range) { 
    double raw = range / 10.0;
    double mag = pow(10.0, floor(log10(raw)));
    double norm = raw / mag;
    if (norm < 1.5) return 1.0 * mag;
    if (norm < 3.5) return 2.0 * mag;
    if (norm < 7.5) return 5.0 * mag;
    return 10.0 * mag;
}
void DrawScene(HDC hdc) {
    RECT rect = {0, 0, W, H};
    FillRect(hdc, &rect, (HBRUSH)GetStockObject(WHITE_BRUSH));
    SetBkMode(hdc, TRANSPARENT);
    char buf[32];
    int axisX = ScreenX(0.0);
    if (axisX < 0) axisX = 0;
    if (axisX >= W) axisX = W - 1;
    int axisY = ScreenY(0.0);
    if (axisY < 0) axisY = 0;
    if (axisY >= H) axisY = H - 1;
    //grid painting
    HPEN gridPen = CreatePen(PS_DOT, 1, RGB(220, 220, 220));
    HPEN oldPen = (HPEN)SelectObject(hdc, gridPen);
    double stepX = CalcTickStep(xmax - xmin);
    double startX = ceil(xmin / stepX) * stepX;
    for (double x = startX; x <= xmax; x += stepX) {
        int sx = ScreenX(x);
        MoveToEx(hdc, sx, 0, NULL);
        LineTo(hdc, sx, H);
    }
    double stepY = CalcTickStep(ymax - ymin);
    double startY = ceil(ymin / stepY) * stepY;
    for (double y = startY; y <= ymax; y += stepY) {
        int sy = ScreenY(y);
        MoveToEx(hdc, 0, sy, NULL);
        LineTo(hdc, W, sy);
    }
    //painting X and Y, lines near numbers
    HPEN axisPen = CreatePen(PS_SOLID, 2, RGB(0, 0, 0));
    SelectObject(hdc, axisPen);
    DeleteObject(gridPen);
    MoveToEx(hdc, 0, axisY, NULL);
    LineTo(hdc, W, axisY);
    MoveToEx(hdc, axisX, 0, NULL);
    LineTo(hdc, axisX, H);
    //lines on X
    for (double x = startX; x <= xmax; x += stepX) {
        if (fabs(x) < stepX * 0.01) continue; 
        int sx = ScreenX(x);
        int tickY1 = (axisY - 4 < 0) ? 0 : axisY - 4;
        int tickY2 = (axisY + 4 >= H) ? H - 1 : axisY + 4;
        MoveToEx(hdc, sx, tickY1, NULL);
        LineTo(hdc, sx, tickY2);
        sprintf(buf, "%.2g", x);
        int textY = (axisY > H - 25) ? axisY - 18 : axisY + 6;
        TextOutA(hdc, sx - 10, textY, buf, strlen(buf));
    }
    //lines on Y
    for (double y = startY; y <= ymax; y += stepY) {
        if (fabs(y) < stepY * 0.01) continue;
        int sy = ScreenY(y);
        int tickX1 = (axisX - 4 < 0) ? 0 : axisX - 4;
        int tickX2 = (axisX + 4 >= W) ? W - 1 : axisX + 4;
        MoveToEx(hdc, tickX1, sy, NULL);
        LineTo(hdc, tickX2, sy);
        sprintf(buf, "%.2g", y);
        int textX = (axisX > W - 45) ? axisX - 38 : axisX + 6;
        TextOutA(hdc, textX, sy - 7, buf, strlen(buf));
    }
    TextOutA(hdc, W - 20, (axisY > H - 25) ? axisY - 20 : axisY + 8, "X", 1);
    TextOutA(hdc, (axisX > W - 25) ? axisX - 20 : axisX + 8, 5, "Y", 1);
    // graph painting
    HPEN graphPen = CreatePen(PS_SOLID, 2, RGB(0, 80, 220));
    SelectObject(hdc, graphPen);
    DeleteObject(axisPen);
    double dx = (xmax - xmin) / W; // small step in painting
    bool prevValid = false;
    int prevSX = 0, prevSY = 0;
    for (int i = 0; i <= W; i++) {
        double x = xmin + i * dx;
        if (isDefined(x)) {
            double y = func(x);
            int sx = ScreenX(x);
            int sy = ScreenY(y);
            if (prevValid) {
                MoveToEx(hdc, prevSX, prevSY, NULL);
                LineTo(hdc, sx, sy);
            }
            prevSX = sx;
            prevSY = sy;
            prevValid = true;
        } else {
            prevValid = false;
        }
    }
    const char* help = "Arrows/WASD: Move | +/-: Zoom | R: Reset";
    TextOutA(hdc, 10, 10, help, strlen(help));
    SelectObject(hdc, oldPen);
    DeleteObject(graphPen);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            DrawScene(hdc);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_KEYDOWN: {
            double dx = (xmax - xmin) * 0.1;
            double dy = (ymax - ymin) * 0.1;
            switch (wParam) {
                case VK_LEFT:  case 'A': xmin -= dx; xmax -= dx; break;
                case VK_RIGHT: case 'D': xmin += dx; xmax += dx; break;
                case VK_UP:    case 'W': ymin += dy; ymax += dy; break;
                case VK_DOWN:  case 'S': ymin -= dy; ymax -= dy; break;
                case VK_OEM_PLUS: case VK_ADD:
                    xmin += dx; xmax -= dx;
                    ymin += dy; ymax -= dy;
                    break;
                case VK_OEM_MINUS: case VK_SUBTRACT: 
                    xmin -= dx; xmax += dx;
                    ymin -= dy; ymax += dy;
                    break;
                case 'R':
                    xmin = init_xmin; xmax = init_xmax;
                    ymin = init_ymin; ymax = init_ymax;
                    break;
                case VK_ESCAPE:
                    PostQuitMessage(0);
                    return 0;
            }
            InvalidateRect(hwnd, NULL, FALSE);
            return 0;
        }
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcA(hwnd, msg, wParam, lParam);
}
int main() {
    setlocale(LC_CTYPE, "Ukrainian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    std::cout << "Побудова графіка y = ((x+2)^2)^(1/3) - ((x-2)^2)^(1/3)\n";
    std::cout << "Введіть xmin: ";
    std::cin >> xmin;
    std::cout << "Введіть xmax: ";
    std::cin >> xmax;
    if (xmin >= xmax) {
        std::cout << "Помилка: xmin має бути меншим за xmax!\n";
        return 1;
    }
    AutoScaleY();
    init_xmin = xmin; init_xmax = xmax;
    init_ymin = ymin; init_ymax = ymax;
    WNDCLASSA wc = {0};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = GetModuleHandleA(NULL);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.lpszClassName = "GraphWindowClass";
    RegisterClassA(&wc);
    RECT wr = {0, 0, W, H};
    AdjustWindowRect(&wr, WS_OVERLAPPEDWINDOW, FALSE);
    HWND hwnd = CreateWindowA(
        "GraphWindowClass", "Графік функції (Варіант 20)",
        WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        CW_USEDEFAULT, CW_USEDEFAULT,
        wr.right - wr.left, wr.bottom - wr.top,
        NULL, NULL, wc.hInstance, NULL
    );
    MSG msg;
    while (GetMessageA(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return 0;
}
//-lgdi32