//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: intelligent
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 256

void sanitize_url(char *url) {
  char *p = url;
  char *q = url;
  char *r = NULL;

  // Strip leading and trailing spaces
  while (*p && isspace(*p)) {
    p++;
  }
  while (*q && isspace(*q)) {
    q--;
  }

  // Convert invalid characters to their hexadecimal equivalents
  while (*p) {
    if (!isalnum(*p) && *p != '-' && *p != '_') {
      r = malloc(MAX_URL_LENGTH);
      sprintf(r, "%x", (int)*p);
      char *s = strchr(url, *p);
      memcpy(s, r, MAX_URL_LENGTH);
      free(r);
    } else {
      p++;
    }
  }

  // Replace consecutive special characters with a single underscore
  while (q) {
    if (*q == '/' && *(q - 1) == '/') {
      *(q - 1) = '_';
    } else {
      q++;
    }
  }

  // Strip unnecessary characters
  if (r) {
    free(r);
  }

  // Return the sanitized URL
  return url;
}

int main() {
  char url[] = "This is a sample URL with some invalid characters! $%^&*";
  sanitize_url(url);
  printf("%s", url);

  return 0;
}