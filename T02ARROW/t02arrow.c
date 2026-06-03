/* FILE NAME: t02arrow.c
 * PROGRAMMER: VP1
 * DATE: 02.06.2026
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
  hWnd = CreateWindowA(WND_CLASS_NAME, "text", WS_CLIPCHILDREN | WS_OVERLAPPEDWINDOW | WS_VISIBLE, 100, 100, 800, 600, NULL, NULL, hInstance, NULL);
  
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

VOID Strelka( HDC hDC, HWND hWnd, POINT* pt, INT xc, INT yc, DOUBLE l )
{ 
  POINT tochki[] = { { 0, (INT)l }, { (INT)(l * 3 / 4), 0 }, { (INT)(l / 2), 0 }, { (INT)(l / 2), -(INT)l }, { -(INT)(l / 2), -(INT)l }, { -(INT)(l / 2), 0 }, { -(INT)(l * 3 / 4), 0 } },
    tochki2[sizeof(tochki) / sizeof(tochki[0])],
    pramougolnik[] = { { (INT)(l / 2), -(INT)l }, { (INT)(l / 2), -3 * (INT)(l / 2) }, { -(INT)(l / 2), -3 * (INT)(l / 2) }, { -(INT)(l / 2), -(INT)l } },
    pramougolnik2[sizeof(pramougolnik) / sizeof(pramougolnik[0])];
  DOUBLE len, xx, yy;
  INT i, N = sizeof(tochki) / sizeof(tochki[0]), N2 = sizeof(pramougolnik) / sizeof(pramougolnik[0]), ptx = pt->x, pty = pt->y;
  HPEN hpen;
  HBRUSH hbr;

  len = hypot((DOUBLE)(ptx - xc), (DOUBLE)(pty - yc)), xx = xc + (ptx - xc) * l / len, yy = yc + (pty - yc) * l / len;

  //MoveToEx(hDC, xc, yc, NULL);
  //LineTo(hDC, (INT)xx, (INT)yy);
  for (i = 0; i < N; i++)
  {
    tochki2[i].x = xc + tochki[i].x * (pty - yc) / len + tochki[i].y * (ptx - xc) / len;
    tochki2[i].y = yc + tochki[i].y * (pty - yc) / len - tochki[i].x * (ptx - xc) / len;
  }

   for (i = 0; i < N2; i++)
   {
     pramougolnik2[i].x = xc + pramougolnik[i].x * (pty - yc) / len + pramougolnik[i].y * (ptx - xc) / len;
     pramougolnik2[i].y = yc + pramougolnik[i].y * (pty - yc) / len - pramougolnik[i].x * (ptx - xc) / len;
   }

  SelectObject(hDC, GetStockObject(DC_BRUSH));

  SetDCBrushColor(hDC, RGB(rand() % 256, rand() % 256, rand() % 256));
  Polygon(hDC, tochki2, N);

  SetDCBrushColor(hDC, RGB(rand() % 256, rand() % 256, rand() % 256));
  Polygon(hDC, pramougolnik2, N2);
}

/*VOID Narisovat(HDC* hMemDC, HBITMAP* hBm, HWND hWnd, INT kolichestvo, DOUBLE razmer)
{
  HDC hDC;
  POINT pt;

  if (*hBm != NULL)
      DeleteObject(*hBm);
  hDC = GetDC(hWnd);
  *hBm = CreateCompatibleBitmap(hDC, w, h);
  ReleaseDC(hWnd, hDC);
  SelectObject(*hMemDC, *hBm);

  GetCursorPos(&pt);
  ScreenToClient(hWnd, &pt);

  SetDCBrushColor(*hMemDC, RGB(255, 255, 255));
  Rectangle(*hMemDC, 0, 0, w, h);

    srand(30);
    for (i = 0; i < kolichestvo; i++)
      Strelka(*hMemDC, hWnd, &pt, rand() % w, rand() % h, razmer);

}*/

LRESULT CALLBACK MyWindowFunc( HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam )
{
  HDC hDC;
  static HDC hMemDC;
  static HBITMAP hBm;
  PAINTSTRUCT ps;
  HPEN hpen;
  HBRUSH hbr;
  static DWORD w, h;
  POINT pt;
  static INT r = 0, g = 0, b = 0;
  INT i, kolichestvo = 100;
  DOUBLE razmer = 20.0;

  switch (Msg)
  {
  case WM_CREATE:
    hDC = GetDC(hWnd);
    hMemDC = CreateCompatibleDC(hDC);
    ReleaseDC(hWnd, hDC);
    //SetTimer(hWnd, 30, 100, NULL);
    return 0;
  case WM_SIZE:
    w = LOWORD(lParam);
    h = HIWORD(lParam);

    if (hBm != NULL)
      DeleteObject(hBm);
    hDC = GetDC(hWnd);
    hBm = CreateCompatibleBitmap(hDC, w, h);
    ReleaseDC(hWnd, hDC);
    SelectObject(hMemDC, hBm);

    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);

    SetDCBrushColor(hMemDC, RGB(255, 255, 255));
    Rectangle(hMemDC, 0, 0, w, h);

    srand(30);
    for (i = 0; i < kolichestvo; i++)
      Strelka(hMemDC, hWnd, &pt, rand() % w, rand() % h, razmer);
    //Narisovat(HDC* hMemDC, HBITMAP* hBm, HWND hWnd)

    return 0;
  case WM_MOUSEMOVE:
    InvalidateRect(hWnd, NULL, FALSE);
    return 0;
  case WM_PAINT:
    hDC = BeginPaint(hWnd, &ps);

    //SetDCBrushColor(hDC, RGB(255, 255, 255));
    //Rectangle(hDC, 0, 0, w, h);
      
    BitBlt(hDC, 0, 0, w, h, hMemDC, 0, 0, SRCCOPY);

    if (hBm != NULL)
      DeleteObject(hBm);
    hDC = GetDC(hWnd);
    hBm = CreateCompatibleBitmap(hDC, w, h);
    ReleaseDC(hWnd, hDC);
    SelectObject(hMemDC, hBm);

    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);

    SetDCBrushColor(hMemDC, RGB(255, 255, 255));
    Rectangle(hMemDC, 0, 0, w, h);

    srand(30);
    for (i = 0; i < kolichestvo; i++)
      Strelka(hMemDC, hWnd, &pt, rand() % w, rand() % h, razmer);

    EndPaint(hWnd, &ps);

    return 0;
  case WM_ERASEBKGND:
    return 1;
  case WM_DESTROY:
    DeleteObject(hBm);
    DeleteDC(hMemDC);
    //KillTimer(hWnd, 30);
    PostMessage(NULL, WM_QUIT, 0, 0);
    return 0;
  }                     
  return DefWindowProc(hWnd, Msg, wParam, lParam);
}