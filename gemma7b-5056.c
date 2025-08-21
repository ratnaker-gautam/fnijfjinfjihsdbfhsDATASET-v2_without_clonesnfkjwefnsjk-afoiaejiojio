//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: ultraprecise
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

void sanitize_url(char *url) {
  char *p = url;
  char *start = url;
  int i = 0;

  // Strip leading and trailing spaces
  while (*p == ' ') {
    p++;
  }
  url = p;

  // Remove invalid characters
  while (*p) {
    if (!isalnum(*p) && *p != '-' && *p != '_' && *p != '.') {
      *p = 0;
    } else {
      p++;
    }
  }

  // Normalize case
  p = start;
  while (*p) {
    *p = tolower(*p);
  }

  // Trim trailing empty spaces
  while (*p && *p == ' ') {
    p--;
  }

  // Null-terminate the sanitized URL
  *p = 0;

  // Return the sanitized URL
  return url;
}

int main() {
  char url[MAX_URL_LENGTH] = "  abc-123!@#$%^&*()_+-.. ";

  sanitize_url(url);

  printf("%s\n", url);

  return 0;
}