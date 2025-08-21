//GEMINI-pro DATASET v1.0 Category: Syntax parsing ; Style: mind-bending
#include <stdlib.h>
#include <stdio.h>

int main() {
  const char *code = "int main() { return 0; }";
  int i = 0, j = 0, k = 0, l = 0, m = 0, n = 0;
  while (code[i] != '\0') {
    switch (code[i]) {
      case 'i':
        j = i + 1;
        while (code[j] != 'n' && code[j] != ' ') j++;
        if (code[j] == 'n') {
          k = j + 1;
          while (code[k] != 't' && code[k] != ' ') k++;
          if (code[k] == 't') {
            l = k + 1;
            while (code[l] != '(' && code[l] != ' ') l++;
            if (code[l] == '(') {
              m = l + 1;
              while (code[m] != ')' && code[m] != ' ') m++;
              if (code[m] == ')') {
                n = m + 1;
                while (code[n] != '{' && code[n] != ' ') n++;
                if (code[n] == '{') {
                  printf("Parsed: int main() {\n");
                }
              }
            }
          }
        }
        break;
      case 'r':
        j = i + 1;
        while (code[j] != 'e' && code[j] != ' ') j++;
        if (code[j] == 'e') {
          k = j + 1;
          while (code[k] != 't' && code[k] != ' ') k++;
          if (code[k] == 't') {
            l = k + 1;
            while (code[l] != 'u' && code[l] != ' ') l++;
            if (code[l] == 'u') {
              m = l + 1;
              while (code[m] != 'r' && code[m] != ' ') m++;
              if (code[m] == 'r') {
                n = m + 1;
                while (code[n] != 'n' && code[n] != ' ') n++;
                if (code[n] == 'n') {
                  printf("Parsed: return\n");
                }
              }
            }
          }
        }
        break;
      default:
        break;
    }
    i++;
  }
  return 0;
}