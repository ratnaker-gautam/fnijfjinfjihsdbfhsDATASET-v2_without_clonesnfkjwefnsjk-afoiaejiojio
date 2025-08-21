//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LENGTH 255

void sanitize_url(char *url) {
  char *p = url;
  char *q = url;
  int i = 0;
  int state = 0;

  for (; *p && i < MAX_URL_LENGTH; p++) {
    switch (state) {
      case 0:
        if (*p == '/') {
          state = 1;
          q = p;
        } else if (*p == ' ') {
          state = 2;
          q = p;
        } else if (*p == '%') {
          state = 3;
          q = p;
        } else if (*p == '?') {
          state = 4;
          q = p;
        } else {
          *q = *p;
          q++;
        }
        break;
      case 1:
        if (*p == '/') {
          state = 0;
          q = p;
        } else if (*p == ' ') {
          state = 2;
          q = p;
        } else if (*p == '%') {
          state = 3;
          q = p;
        } else if (*p == '?') {
          state = 4;
          q = p;
        } else {
          *q = *p;
          q++;
        }
        break;
      case 2:
        if (*p == ' ') {
          state = 0;
          q = p;
        } else if (*p == '%') {
          state = 3;
          q = p;
        } else if (*p == '?') {
          state = 4;
          q = p;
        } else {
          *q = *p;
          q++;
        }
        break;
      case 3:
        if (*p == '%') {
          state = 0;
          q = p;
        } else if (*p == '?') {
          state = 4;
          q = p;
        } else {
          *q = *p;
          q++;
        }
        break;
      case 4:
        if (*p == '?') {
          state = 0;
          q = p;
        } else {
          *q = *p;
          q++;
        }
        break;
    }

    i++;
  }

  *q = '\0';
}

int main() {
  char url[] = "This is a url with some special characters!%20$%^&*()_?";
  sanitize_url(url);
  printf("%s\n", url);

  return 0;
}