//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  char str[] = "This is a string, with a lot of text, that will be beautified.";
  char beautified_str[1024];
  int i = 0, j = 0, k = 0, l = 0, m = 0, n = 0, o = 0, p = 0, q = 0, r = 0, s = 0, t = 0, u = 0, v = 0, w = 0, x = 0, y = 0, z = 0;

  for (i = 0; str[i] != '\0'; i++) {
    switch (str[i]) {
      case 'a':
        beautified_str[j++] = 'A';
        break;
      case 'b':
        beautified_str[j++] = 'B';
        break;
      case 'c':
        beautified_str[j++] = 'C';
        break;
      case 'd':
        beautified_str[j++] = 'D';
        break;
      case 'e':
        beautified_str[j++] = 'E';
        break;
      case 'f':
        beautified_str[j++] = 'F';
        break;
      case 'g':
        beautified_str[j++] = 'G';
        break;
      case 'h':
        beautified_str[j++] = 'H';
        break;
      case 'i':
        beautified_str[j++] = 'I';
        break;
      case 'j':
        beautified_str[j++] = 'J';
        break;
      case 'k':
        beautified_str[j++] = 'K';
        break;
      case 'l':
        beautified_str[j++] = 'L';
        break;
      case 'm':
        beautified_str[j++] = 'M';
        break;
      case 'n':
        beautified_str[j++] = 'N';
        break;
      case 'o':
        beautified_str[j++] = 'O';
        break;
      case 'p':
        beautified_str[j++] = 'P';
        break;
      case 'q':
        beautified_str[j++] = 'Q';
        break;
      case 'r':
        beautified_str[j++] = 'R';
        break;
      case 's':
        beautified_str[j++] = 'S';
        break;
      case 't':
        beautified_str[j++] = 'T';
        break;
      case 'u':
        beautified_str[j++] = 'U';
        break;
      case 'v':
        beautified_str[j++] = 'V';
        break;
      case 'w':
        beautified_str[j++] = 'W';
        break;
      case 'x':
        beautified_str[j++] = 'X';
        break;
      case 'y':
        beautified_str[j++] = 'Y';
        break;
      case 'z':
        beautified_str[j++] = 'Z';
        break;
      default:
        beautified_str[j++] = str[i];
    }

    if (str[i] == ' ' || str[i] == '\n') {
      beautified_str[j++] = ' ';
    }
  }

  beautified_str[j] = '\0';

  printf("%s\n", beautified_str);

  return 0;
}