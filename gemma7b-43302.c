//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: paranoid
#include <stdio.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

char buffer[MAX_BUFFER_SIZE];

void parse_c_syntax(char *source)
{
  char *p = source;
  int state = 0;

  while (p && *p)
  {
    switch (state)
    {
      case 0:
        if (*p == '{' || *p == '(')
        {
          state = 1;
          buffer[0] = *p;
        }
        else if (*p == '#')
        {
          state = 2;
          buffer[0] = *p;
        }
        else
        {
          state = 3;
          buffer[0] = *p;
        }
        break;

      case 1:
        if (*p == '}')
        {
          state = 0;
          buffer[1] = *p;
        }
        else if (*p == ')')
        {
          state = 0;
          buffer[1] = *p;
        }
        else
        {
          state = 1;
          buffer[1] = *p;
        }
        break;

      case 2:
        if (*p == '}')
        {
          state = 0;
          buffer[1] = *p;
        }
        else if (*p == ')')
        {
          state = 0;
          buffer[1] = *p;
        }
        else
        {
          state = 2;
          buffer[1] = *p;
        }
        break;

      case 3:
        if (*p == ';')
        {
          state = 0;
          buffer[1] = *p;
        }
        else
        {
          state = 3;
          buffer[1] = *p;
        }
        break;
    }
    p++;
  }

  printf("Parsed C syntax: %s\n", buffer);
}

int main()
{
  parse_c_syntax("int main() { return 0; }");
  parse_c_syntax("void foo() {}");
  parse_c_syntax("#define BAR 10");

  return 0;
}