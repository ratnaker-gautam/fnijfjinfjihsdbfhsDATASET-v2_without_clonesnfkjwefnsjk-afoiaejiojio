//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 255

void sanitize_url(char *url) {
  char *p = url;
  char *start = NULL;
  char *end = NULL;

  // Strip leading and trailing spaces
  while (*p && isspace(*p)) {
    p++;
  }

  // Find the start of the URL
  while (*p && !isalnum(*p)) {
    p++;
  }

  // Find the end of the URL
  end = strchr(p, '?');
  if (end) {
    *end = '\0';
  }

  // Normalize uppercase letters
  for (p = start; p && *p; p++) {
    *p = tolower(*p);
  }

  // Remove invalid characters
  p = strpbrk(start, "!%*()\\^_`{}|");
  if (p) {
    *p = '\0';
  }

  // Return the sanitized URL
  return url;
}

int main() {
  char url[MAX_URL_LENGTH] = "  http://example.com/path?query=with%20special%20characters!#*";

  sanitize_url(url);

  printf("Sanitized URL: %s\n", url);

  return 0;
}