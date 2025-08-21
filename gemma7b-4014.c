//Gemma-7B DATASET v1.0 Category: Cat Language Translator ; Style: careful
#include <stdio.h>
#include <string.h>

void translate(char *source, char *target) {
  char *pSource = source;
  char *pTarget = target;

  while (*pSource) {
    switch (*pSource) {
      case 'a':
        *pTarget = 'a';
        break;
      case 'b':
        *pTarget = 'b';
        break;
      case 'c':
        *pTarget = 'c';
        break;
      case 'd':
        *pTarget = 'd';
        break;
      case 'e':
        *pTarget = 'e';
        break;
      case 'f':
        *pTarget = 'f';
        break;
      case 'g':
        *pTarget = 'g';
        break;
      case 'h':
        *pTarget = 'h';
        break;
      case 'i':
        *pTarget = 'i';
        break;
      case 'j':
        *pTarget = 'j';
        break;
      case 'k':
        *pTarget = 'k';
        break;
      case 'l':
        *pTarget = 'l';
        break;
      case 'm':
        *pTarget = 'm';
        break;
      case 'n':
        *pTarget = 'n';
        break;
      case 'o':
        *pTarget = 'o';
        break;
      case 'p':
        *pTarget = 'p';
        break;
      case 'q':
        *pTarget = 'q';
        break;
      case 'r':
        *pTarget = 'r';
        break;
      case 's':
        *pTarget = 's';
        break;
      case 't':
        *pTarget = 't';
        break;
      case 'u':
        *pTarget = 'u';
        break;
      case 'v':
        *pTarget = 'v';
        break;
      case 'w':
        *pTarget = 'w';
        break;
      case 'x':
        *pTarget = 'x';
        break;
      case 'y':
        *pTarget = 'y';
        break;
      case 'z':
        *pTarget = 'z';
        break;
      default:
        *pTarget = *pSource;
    }

    pSource++;
    pTarget++;
  }

  *pTarget = '\0';
}

int main() {
  char source[] = "Hello, world!";
  char target[256];

  translate(source, target);

  printf("%s", target);

  return 0;
}