//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

void parse_syntax(char *source)
{
  char state = 'S';
  int i = 0;

  while (source[i] != '\0')
  {
    switch (state)
    {
      case 'S':
        if (source[i] == '{' || source[i] == '[')
        {
          state = 'A';
        }
        else if (source[i] == '(')
        {
          state = 'B';
        }
        else
        {
          printf("Syntax error!\n");
          exit(1);
        }
        break;

      case 'A':
        if (source[i] == '}')
        {
          state = 'S';
        }
        else
        {
          printf("Syntax error!\n");
          exit(1);
        }
        break;

      case 'B':
        if (source[i] == ')')
        {
          state = 'S';
        }
        else
        {
          printf("Syntax error!\n");
          exit(1);
        }
        break;
    }

    i++;
  }

  if (state == 'S')
  {
    printf("Syntax accepted!\n");
  }
  else
  {
    printf("Syntax error!\n");
    exit(1);
  }
}

int main()
{
  parse_syntax("{{()}()}()}");
  return 0;
}