/* Pavlov Vlaimir, 10-1, 01.06.2026 */
#include <stdio.h>
#include <windows.h>

void main(void)
{  
  int l = 0, r = 101, res;

  MessageBox(NULL, "Загадай число от 0 до 100", "тест", MB_OK | MB_ICONQUESTION);
  if (MessageBox(NULL, "Загадал?", "тест", MB_YESNO | MB_ICONQUESTION) == IDNO)
  {
    MessageBox(NULL, "Ну блин(", "тест", MB_OK | MB_ICONQUESTION);
    return;
  }

  while (1)
  {
    int m = (l + r) / 2;

    unsigned char s[100];
    sprintf(s, "Твоё число больше чем %i?", m);
    
    res = MessageBox(NULL, s, "тест", MB_YESNOCANCEL | MB_ICONQUESTION);
    if (res == IDYES)
      l = m + 1;
    else if (res == IDNO)
      r = m - 1;
    else
    {
      sprintf(s, "Ты загадал %i!", m);
      if (MessageBox(NULL, s, "тест", MB_YESNO | MB_ICONQUESTION) == IDYES)
        return;                    
      else
      {
        while (MessageBox(NULL, "Ты обманщик!", "тест", MB_YESNO | MB_ICONQUESTION) != IDYES);
        return;
      }                                 
    }
    if (l >= r)
    {
        while (MessageBox(NULL, "Ты обманщик!", "тест", MB_YESNO | MB_ICONQUESTION) != IDYES);
        return;
    }
  }
}