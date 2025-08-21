//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LENGTH 2048

void sanitize_url(char *url) {
  char *p = url;
  char *q = url;
  char escaped_char;

  while (*p) {
    if (*p == '%') {
      p++;
      escaped_char = (p - url) ? *(p - 1) : '\0';
      switch (escaped_char) {
        case 'A': case 'a':
        case 'B': case 'b':
        case 'C': case 'c':
        case 'D': case 'd':
        case 'E': case 'e':
        case 'F': case 'f':
        case 'G': case 'g':
        case 'H': case 'h':
        case 'I': case 'i':
        case 'J': case 'j':
        case 'K': case 'k':
        case 'L': case 'l':
        case 'M': case 'm':
        case 'N': case 'n':
        case 'O': case 'o':
        case 'P': case 'p':
        case 'Q': case 'q':
        case 'R': case 'r':
        case 'S': case 's':
        case 'T': case 't':
        case 'U': case 'u':
        case 'V': case 'v':
        case 'W': case 'w':
        case 'X': case 'x':
        case 'Y': case 'y':
        case 'Z': case 'z':
          *q = '%25';
          break;
        default:
          *q = escaped_char;
          break;
      }
      p++;
      q++;
    } else {
      *q = *p;
      q++;
    }
  }

  *q = '\0';
}

int main() {
  char url[MAX_URL_LENGTH] = "abc%25xyz.com";
  sanitize_url(url);
  printf("%s\n", url);

  return 0;
}