//Gemma-7B DATASET v1.0 Category: Text to Morse code conversion ; Style: artistic
#include <stdio.h>
#include <string.h>

int main()
{
  char str[] = "Morse Code is fun!";
  int i, j, k, l;

  for (i = 0; str[i] != '\0'; i++)
  {
    switch (str[i])
    {
      case 'a':
        for (j = 0; j < 3; j++)
          printf(".- ");
        break;
      case 'b':
        for (j = 0; j < 3; j++)
          printf("- ");
        break;
      case 'c':
        for (j = 0; j < 3; j++)
          printf(". ");
        break;
      case 'd':
        printf("- ");
        break;
      case 'e':
        printf(". ");
        break;
      case 'f':
        for (j = 0; j < 3; j++)
          printf(". ");
        break;
      case 'g':
        for (j = 0; j < 3; j++)
          printf("- ");
        break;
      case 'h':
        for (j = 0; j < 3; j++)
          printf(".. ");
        break;
      case 'i':
        printf("-- ");
        break;
      case 'j':
        for (j = 0; j < 3; j++)
          printf(".- ");
        break;
      case 'k':
        printf("-.. ");
        break;
      case 'l':
        for (j = 0; j < 3; j++)
          printf(".. ");
        break;
      case 'm':
        for (j = 0; j < 3; j++)
          printf("- ");
        break;
      case 'n':
        printf("- ");
        break;
      case 'o':
        for (j = 0; j < 3; j++)
          printf(".... ");
        break;
      case 'p':
        for (j = 0; j < 3; j++)
          printf(". ");
        break;
      case 'q':
        for (j = 0; j < 3; j++)
          printf("-.. ");
        break;
      case 'r':
        printf(".- ");
        break;
      case 's':
        for (j = 0; j < 3; j++)
          printf(".. ");
        break;
      case 't':
        printf("- ");
        break;
      case 'u':
        for (j = 0; j < 3; j++)
          printf(". ");
        break;
      case 'v':
        for (j = 0; j < 3; j++)
          printf(".. ");
        break;
      case 'w':
        printf(". ");
        break;
      case 'x':
        for (j = 0; j < 3; j++)
          printf("- ");
        break;
      case 'y':
        for (j = 0; j < 3; j++)
          printf(".. ");
        break;
      case 'z':
        for (j = 0; j < 3; j++)
          printf(".... ");
        break;
    }

    printf(" ");
  }

  printf("\n");

  return 0;
}