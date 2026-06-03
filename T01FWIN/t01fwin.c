/* FILE NAME: t01fwin.c
 * PROGRAMMER: VP1
 * DATE: 01.06.2026
 * PURPOSE: WinAPI first sample.
 */

#include <windows.h>
#include <math.h>

#define WND_CLASS_NAME "Minecraft"

LRESULT CALLBACK MyWindowFunc(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam);

INT WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, CHAR *CmdLine, INT ShowCmd)
{
  HWND hWnd;
  WNDCLASS wc;
  MSG msg;
  
  /* Window class register */
  wc.style = CS_HREDRAW | CS_VREDRAW;
  wc.cbClsExtra = 0;
  wc.cbWndExtra = 0;
  wc.hbrBackground = (HBRUSH)COLOR_WINDOW;
  wc.hCursor = LoadCursor(NULL, IDC_CROSS);
  wc.hIcon = LoadIcon(NULL, IDI_WINLOGO);
  wc.hInstance = hInstance;
  wc.lpszMenuName = NULL;
  wc.lpszClassName = WND_CLASS_NAME;
  wc.lpfnWndProc = MyWindowFunc;

  if (!RegisterClass(&wc))
  {
    MessageBox(NULL, "Error RegisterClass", "ERROR", MB_ICONERROR | MB_OK);
    return 0;
  }

  /* Create window */
  hWnd = CreateWindow(WND_CLASS_NAME, "text", WS_CLIPCHILDREN | WS_OVERLAPPEDWINDOW | WS_VISIBLE, 100, 100, 800, 600, NULL, NULL, hInstance, NULL);
  
  //CreateWindow("BUTTON", "Uvelichit'", WS_CHILD | WS_VISIBLE, 700, 500, 800, 600, hWnd, (hMenu)1, hInstance, NULL);
  
  //CreateWindow("BUTTON", "Uvelichit'", WS_CHILD | WS_VISIBLE, 700, 500, 800, 600, hWnd, (hMenu)2, hInstance, NULL);

  /* Main program loop */
  while (GetMessage(&msg, NULL, 0, 0))
  {
    TranslateMessage(&msg);
    DispatchMessage(&msg);
  }

  return 30;
}

LRESULT CALLBACK MyWindowFunc(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam)
{
  HDC hDC;
  PAINTSTRUCT ps;
  HPEN hpen;
  HBRUSH hbr;
  DWORD w = LOWORD(lParam), h = HIWORD(lParam);
  CURSORINFO ci;
  static INT r = 0, g = 255, b = 0;

  switch (Msg)
  {
  case WM_MOUSEMOVE:
    GetCursorPos(&ci.ptScreenPos);
    b = (INT)(sin((FLOAT)ci.ptScreenPos.x / 100.0f) * sin((FLOAT)ci.ptScreenPos.x / 100.0f) * 255.0f);
    g = (INT)(sin((FLOAT)ci.ptScreenPos.y / 100.0f) * sin((FLOAT)ci.ptScreenPos.y / 100.0f) * 255.0f);
    InvalidateRect(hWnd, NULL, FALSE);

    return 0;
  case WM_PAINT:
    hDC = BeginPaint(hWnd, &ps);
    hpen = CreatePen(PS_SOLID, 3, RGB(255, 0, 0));
    hbr = CreateSolidBrush(RGB(r, g, b));

    SelectObject(hDC, hpen);
    SelectObject(hDC, hbr);
    
    Ellipse(hDC, 0, 0, 100, 100);
    Ellipse(hDC, 50, 50, 100, 100);

    DeleteObject(hpen);                   
    DeleteObject(hbr);

    EndPaint(hWnd, &ps);

    return 0;
  case WM_DESTROY:
    PostMessage(NULL, WM_QUIT, 0, 0);
    return 0;
  }                     
  return DefWindowProc(hWnd, Msg, wParam, lParam);
}