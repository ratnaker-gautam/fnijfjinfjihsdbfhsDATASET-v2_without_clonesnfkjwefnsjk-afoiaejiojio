//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: modular
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 256

void sanitize_url(char *url) {
  char *p = url;
  char *q = url;
  char *r = url + MAX_URL_LENGTH - 1;

  // Remove leading and trailing spaces
  while (*p && isspace(*p)) {
    p++;
  }
  while (*r && isspace(*r)) {
    r--;
  }

  // Convert uppercase letters to lowercase
  for (; q <= r; q++) {
    *q = tolower(*q);
  }

  // Normalize special characters
  for (; p <= r; p++) {
    switch (*p) {
      case '\\':
      case '/':
      case '*':
      case '"':
      case '?':
      case '#':
      case '$':
      case '&':
      case '(':
      case ')':
      case '[':
      case ']':
        *p = '_';
    }
  }

  // Remove duplicate consecutive special characters
  q = url;
  while (*p && *q) {
    if (*p == *q && *p != '_') {
      p++;
    } else {
      q = p;
    }
  }

  // Copy the sanitized URL to the original buffer
  strcpy(url, q);

  // Null terminate the string
  url[r - q] = '\0';
}

int main() {
  char url[MAX_URL_LENGTH] = "This is a sample URL with special characters!#!$%^&*";
  sanitize_url(url);
  printf("%s\n", url);

  return 0;
}