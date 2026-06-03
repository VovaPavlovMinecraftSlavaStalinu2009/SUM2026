/* FILE NAME: t03clock.c
 * PROGRAMMER: VP1
 * DATE: 03.06.2026
 * PURPOSE: WinAPI first sample.
 */

#include <windows.h>
#include <stdio.h>
#include <math.h>
       
#define WND_CLASS_NAME "Minecraft"

#define PI 3.1415926535

LRESULT CALLBACK MyWindowFunc( HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam );

INT WINAPI WinMain( HINSTANCE hInstance, HINSTANCE hPrevInstance, CHAR *CmdLine, INT ShowCmd )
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
  hWnd = CreateWindowA(WND_CLASS_NAME, "text", WS_CLIPCHILDREN | WS_OVERLAPPEDWINDOW | WS_VISIBLE, 100, 100, 600, 600, NULL, NULL, hInstance, NULL);

  /* Main program loop */
  while (GetMessage(&msg, NULL, 0, 0))
  {
    TranslateMessage(&msg);
    DispatchMessage(&msg);
  }

  return 30;
}

VOID Strelka( HDC hDC, HWND hWnd, INT xxx, INT yyy, INT xc, INT yc, DOUBLE l )
{ 
  POINT tochki[] = { { 0, (INT)l }, { (INT)(l * 3 / 4), 0 }, { (INT)(l / 2), 0 }, { (INT)(l / 2), -(INT)l }, { -(INT)(l / 2), -(INT)l }, { -(INT)(l / 2), 0 }, { -(INT)(l * 3 / 4), 0 } },
    tochki2[sizeof(tochki) / sizeof(tochki[0])],
    pramougolnik[] = { { (INT)(l / 2), -(INT)l }, { (INT)(l / 2), -3 * (INT)(l / 2) }, { -(INT)(l / 2), -3 * (INT)(l / 2) }, { -(INT)(l / 2), -(INT)l } },
    pramougolnik2[sizeof(pramougolnik) / sizeof(pramougolnik[0])];
  DOUBLE len, xx, yy;
  INT i, N = sizeof(tochki) / sizeof(tochki[0]), N2 = sizeof(pramougolnik) / sizeof(pramougolnik[0]), ptx = xxx, pty = yyy;
  HPEN hpen;
  HBRUSH hbr;

  len = hypot((DOUBLE)(ptx - xc), (DOUBLE)(pty - yc)), xx = xc + (ptx - xc) * l / len, yy = yc + (pty - yc) * l / len;
                       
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

LRESULT CALLBACK MyWindowFunc( HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam )
{
  HDC hDC;
  static HDC hMemDC, hMemDCClockface;
  static HBITMAP hBm, hBmClockface;
  static BITMAP bm;
  PAINTSTRUCT ps;
  HPEN hpen;
  HBRUSH hbr;
  static DWORD w, h;
  POINT pt;
  char err[100];
  INT gle;
  SYSTEMTIME st;

  switch (Msg)
  {
  case WM_CREATE:
    /* Create compatible */
    hDC = GetDC(hWnd);
    hMemDC = CreateCompatibleDC(hDC);
    hMemDCClockface = CreateCompatibleDC(hDC);
    ReleaseDC(hWnd, hDC);

    /* Load clockface image */
    hBmClockface = LoadImage(NULL, "clockface.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
    if (hBmClockface == NULL)
    {
      gle = GetLastError();
      sprintf(err, "Изображение не загрузилось\n\nGetLastError(): %i", gle);
      MessageBox(NULL, err, "Ошибка", MB_ICONERROR | MB_OK);
      PostMessage(NULL, WM_QUIT, 0, 0);
      return 0;
    }
    SelectObject(hMemDCClockface, hBmClockface);

    /* Pen for clock hands */
    hpen = CreatePen(PS_SOLID, 5, RGB(200, 0, 0));
    SetTimer(hWnd, 30, 100, NULL);
    return 0;
  case WM_SIZE:
    w = LOWORD(lParam);
    h = HIWORD(lParam);

    /* Create background image */
    if (hBm != NULL)
      DeleteObject(hBm);
    hDC = GetDC(hWnd);
    hBm = CreateCompatibleBitmap(hDC, w, h);
    ReleaseDC(hWnd, hDC);
    SelectObject(hMemDC, hBm);
    SendMessage(hWnd, WM_TIMER, 30, 0);
    return 0;
  case WM_TIMER:
    /* Draw frame */
    SetDCBrushColor(hMemDC, RGB(255, 255, 255));
    Rectangle(hMemDC, 0, 0, w, h);

    StretchBlt(hMemDC, 0, 0, w, h, hMemDCClockface, 124, 52, bm.bmWidth - 232, bm.bmHeight - 98, SRCCOPY);

    SelectObject(hMemDCClockface, hBmClockface);
    GetObject(hBmClockface, sizeof(BITMAP), &bm);
    SetStretchBltMode(hMemDCClockface, COLORONCOLOR);

    GetLocalTime(&st);

    /* Risuem strelku, kotoraya napravlena iz centra okna v secundi */
    Strelka(hMemDC, hWnd, tan(st.wSecond * 6), 0, w / 2, h / 2, 20.0); 

    hDC = GetDC(hWnd);
    BitBlt(hDC, 0, 0, w, h, hMemDC, 0, 0, SRCCOPY);
    ReleaseDC(hWnd, hDC);
    return 0; 
  case WM_PAINT:
    hDC = BeginPaint(hWnd, &ps);
  
    BitBlt(hDC, 0, 0, w, h, hMemDC, 0, 0, SRCCOPY);

    //StretchBlt(hDC, 0, 0, w, h, hMemDCClockface, 124, 52, bm.bmWidth - 232, bm.bmHeight - 98, SRCCOPY);                         
                           
    //BitBlt(hDC, 0, 0, w, h, hMemDCStrelki, 0, 0, SRCCOPY);

    EndPaint(hWnd, &ps);

    return 0;
  case WM_ERASEBKGND:
    return 0;
  case WM_DESTROY:
    DeleteObject(hBm);
    DeleteObject(hBmClockface);
    DeleteObject(&bm);
    DeleteDC(hMemDC);
    DeleteDC(hMemDCClockface);
    KillTimer(hWnd, 30);
    PostMessage(NULL, WM_QUIT, 0, 0);
    return 0;
  }                     
  return DefWindowProc(hWnd, Msg, wParam, lParam);
}