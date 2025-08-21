//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LEN 255

void sanitize_url(char *url) {
  char *p = url;
  char *q = url;

  // Strip leading and trailing whitespace
  while (*p && isspace(*p)) {
    p++;
  }
  while (*q && isspace(*q)) {
    q--;
  }

  // Convert uppercase letters to lowercase
  for (; p <= q; p++) {
    if (isupper(*p)) {
      *p = tolower(*p);
    }
  }

  // Replace special characters with underscores
  for (; p <= q; p++) {
    switch (*p) {
      case ';':
      case ':':
      case '/':
      case '?':
      case '#':
      case '$':
      case '%':
      case '&':
      case '*':
      case '+':
        *p = '_';
        break;
    }
  }

  // Normalize URL length
  if (strlen(url) > MAX_URL_LEN) {
    url[MAX_URL_LEN - 1] = '\0';
  }

  // Return the sanitized URL
  return url;
}

int main() {
  char url[MAX_URL_LEN] = "This is a sample URL with special characters and whitespace.";

  sanitize_url(url);

  printf("Sanitized URL: %s\n", url);

  return 0;
}