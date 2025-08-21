//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 255

void sanitize_url(char *url) {
  char *p = url;
  char *start = NULL;
  int i = 0;

  // Remove leading and trailing spaces
  while (*p && isspace(*p)) {
    p++;
  }
  url = p;

  // Remove unnecessary characters
  while (*p) {
    if (!isalnum(*p) && *p != '-' && *p != '_') {
      p++;
    } else {
      start = p;
      i++;
    }
  }

  // Replace consecutive special characters with a single underscore
  if (start) {
    char *q = start;
    while (*q && isalnum(*q)) {
      q++;
    }
    if (q - start > 1) {
      *start = '_';
      q = start + 1;
      while (*q) {
        *q = tolower(*q);
        q++;
      }
    }
  }

  // Trim trailing spaces
  while (*p && isspace(*p)) {
    p--;
  }
  p++;

  // Copy sanitized URL to the original buffer
  memcpy(url, p, strlen(p) + 1);

  // Null-terminate the string
  url[MAX_URL_LENGTH] = '\0';
}

int main() {
  char url[MAX_URL_LENGTH] = "This is a sample URL with special characters!**";
  sanitize_url(url);
  printf("%s\n", url);

  return 0;
}