/* FILE NAME: t04perm.c
 * PROGRAMMER: VP1
 * DATE: 04.06.2026
 * PURPOSE: WinAPI first sample.
*/

#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

#define N 5

VOID Swap( INT* a, INT* b )
{
  INT c = *a;
  *a = *b;
  *b = c;
}

INT perm[N];

VOID Reverse( INT L, INT R )
{
  INT i;
  for (i = 0; i < (R - L) / 2; i++)
    Swap(&perm[L + i], &perm[R - i - 1]);
}

INT NextPerm( CONST CHAR* fName )
{
  INT i, j, v;
  for (i = N - 1; i > 0; i--)
    if (perm[i] > perm[i - 1])
    {
      for (j = N - 1; j >= 0; j--)
        if (perm[j] > perm[i - 1])
        {
          FILE* F = fopen(fName, "a");
          Swap(&perm[i - 1], &perm[j]);
          Reverse(i, N);
          for (v = 0; v < N - 1; v++)
            fprintf(F, "%i, ", perm[v]);
          fprintf(F, "%i - чётность: %s\n", perm[N - 1], (CntInv() % 2 ? "нечётно" : "чётно"));
          fclose(F);
          return 1;
        }
    }
    return 0;
}

INT CntInv()
{
  INT i, j, cnt = 0;
  for (i = N - 1; i >= 0; i--)
    for (j = N - 1; j > i; j--)
      if (perm[i] > perm[j])
        cnt++;
  return cnt;
}

VOID main( VOID )
{
  INT i, v;
  FILE* F;
  F = fopen("cout.txt", "w");
  fclose(F);
  F = fopen("cout.txt", "a");
  
  for (i = 0; i < N; i++)
    perm[i] = i + 1;
  
  if (F == NULL)
    return;
  for (v = 0; v < N - 1; v++)
    fprintf(F, "%i, ", perm[v]);
  fprintf(F, "%i - чётность: %s\n", perm[N - 1], (CntInv() % 2 ? "нечётно" : "чётно"));
  fclose(F);

  while(NextPerm("cout.txt"));
  
  system("pause");
}