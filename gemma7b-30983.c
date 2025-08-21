//Gemma-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
  time_t t;
  srand(time(&t));

  int num1 = rand() % 11;
  int num2 = rand() % 11;
  int num3 = rand() % 11;

  char oracle[] = "The stars align in a favorable position, bringing ";

  switch (num1)
  {
    case 0:
      oracle[14] = 'A';
      break;
    case 1:
      oracle[14] = 'B';
      break;
    case 2:
      oracle[14] = 'C';
      break;
    case 3:
      oracle[14] = 'D';
      break;
    case 4:
      oracle[14] = 'E';
      break;
    case 5:
      oracle[14] = 'F';
      break;
    case 6:
      oracle[14] = 'G';
      break;
    case 7:
      oracle[14] = 'H';
      break;
    case 8:
      oracle[14] = 'I';
      break;
    case 9:
      oracle[14] = 'J';
      break;
    case 10:
      oracle[14] = 'K';
      break;
  }

  switch (num2)
  {
    case 0:
      oracle[20] = 'A';
      break;
    case 1:
      oracle[20] = 'B';
      break;
    case 2:
      oracle[20] = 'C';
      break;
    case 3:
      oracle[20] = 'D';
      break;
    case 4:
      oracle[20] = 'E';
      break;
    case 5:
      oracle[20] = 'F';
      break;
    case 6:
      oracle[20] = 'G';
      break;
    case 7:
      oracle[20] = 'H';
      break;
    case 8:
      oracle[20] = 'I';
      break;
    case 9:
      oracle[20] = 'J';
      break;
    case 10:
      oracle[20] = 'K';
      break;
  }

  switch (num3)
  {
    case 0:
      oracle[26] = 'A';
      break;
    case 1:
      oracle[26] = 'B';
      break;
    case 2:
      oracle[26] = 'C';
      break;
    case 3:
      oracle[26] = 'D';
      break;
    case 4:
      oracle[26] = 'E';
      break;
    case 5:
      oracle[26] = 'F';
      break;
    case 6:
      oracle[26] = 'G';
      break;
    case 7:
      oracle[26] = 'H';
      break;
    case 8:
      oracle[26] = 'I';
      break;
    case 9:
      oracle[26] = 'J';
      break;
    case 10:
      oracle[26] = 'K';
      break;
  }

  printf("%s", oracle);

  return 0;
}