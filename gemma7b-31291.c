//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>

void parse_syntax(char *str)
{
  int i = 0;
  char token[10] = "";
  char state = 'S';

  while (str[i] != '\0')
  {
    switch (state)
    {
      case 'S':
        if (str[i] >= 'a' && str[i] <= 'z')
        {
          token[0] = str[i];
          state = 'T';
        }
        else if (str[i] == '(')
        {
          token[0] = str[i];
          state = 'O';
        }
        else
        {
          printf("Syntax error\n");
          exit(1);
        }
        break;

      case 'T':
        if (str[i] >= 'a' && str[i] <= 'z')
        {
          token[1] = str[i];
          state = 'L';
        }
        else if (str[i] == ')')
        {
          printf("Token: %s\n", token);
          state = 'S';
        }
        else
        {
          printf("Syntax error\n");
          exit(1);
        }
        break;

      case 'O':
        if (str[i] == ')')
        {
          token[0] = str[i];
          state = 'S';
        }
        else
        {
          printf("Syntax error\n");
          exit(1);
        }
        break;

      case 'L':
        if (str[i] == ')')
        {
          printf("Token: %s\n", token);
          state = 'S';
        }
        else
        {
          printf("Syntax error\n");
          exit(1);
        }
        break;
    }

    i++;
  }

  if (state != 'S')
  {
    printf("Syntax error\n");
    exit(1);
  }
}

int main()
{
  parse_syntax("abc(def) ghi");
  return 0;
}