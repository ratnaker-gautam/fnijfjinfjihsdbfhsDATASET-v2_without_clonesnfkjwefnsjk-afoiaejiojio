//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

typedef struct {
  char *name;
  double (*func)(double);
} func_t;

func_t funcs[] = {
  { "sin", sin },
  { "cos", cos },
  { "tan", tan },
  { "asin", asin },
  { "acos", acos },
  { "atan", atan },
  { "sinh", sinh },
  { "cosh", cosh },
  { "tanh", tanh },
  { "asinh", asinh },
  { "acosh", acosh },
  { "atanh", atanh },
  { "log", log },
  { "log10", log10 },
  { "exp", exp },
  { "sqrt", sqrt },
  { "cbrt", cbrt },
  { "fabs", fabs },
  { "floor", floor },
  { "ceil", ceil },
  { "round", round },
  { "trunc", trunc },
  { "fmod", fmod },
  { "pow", pow },
  { "atan2", atan2 },
  { "hypot", hypot },
  { "erf", erf },
  { "erfc", erfc }
};

int num_funcs = sizeof(funcs) / sizeof(func_t);

double get_num(char **str)
{
  double num;
  char *endptr;

  num = strtod(*str, &endptr);
  if (endptr == *str) {
    printf("Error: Invalid number\n");
    exit(1);
  }
  *str = endptr;
  return num;
}

int main(int argc, char **argv)
{
  char *expr, *p, *q;
  int i, j, len, parens;
  double stack[100], *sp;

  if (argc != 2) {
    printf("Usage: %s expression\n", argv[0]);
    exit(1);
  }

  expr = argv[1];
  len = strlen(expr);
  p = expr;
  sp = stack;
  parens = 0;

  while (*p != '\0') {
    if (*p == '(') {
      parens++;
      p++;
    } else if (*p == ')') {
      parens--;
      if (parens < 0) {
        printf("Error: Mismatched parentheses\n");
        exit(1);
      }
      p++;
    } else if (*p == ' ') {
      p++;
    } else {
      q = p;
      while (*q != '\0' && *q != ' ' && *q != '(' && *q != ')') {
        q++;
      }
      *q = '\0';

      for (i = 0; i < num_funcs; i++) {
        if (!strcmp(p, funcs[i].name)) {
          if (sp == stack) {
            printf("Error: Function '%s' requires an argument\n", funcs[i].name);
            exit(1);
          }
          *sp++ = funcs[i].func(*--sp);
          break;
        }
      }

      if (i == num_funcs) {
        *sp++ = get_num(&p);
      }

      p = q;
    }
  }

  if (parens != 0) {
    printf("Error: Mismatched parentheses\n");
    exit(1);
  }

  if (sp == stack) {
    printf("Error: No expression\n");
    exit(1);
  }

  printf("%g\n", *--sp);

  return 0;
}