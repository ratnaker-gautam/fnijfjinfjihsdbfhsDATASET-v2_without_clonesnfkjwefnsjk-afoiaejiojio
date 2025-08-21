//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: optimized
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_URL_LENGTH 256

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
  end = strchr(p, '#');
  if (end) {
    end = NULL;
  }

  // Remove invalid characters
  while (p && *p) {
    if (!isalnum(*p) && *p != '-' && *p != '_') {
      *p = '\0';
    } else {
      p++;
    }
  }

  // Normalize case
  start = url;
  while (*start) {
    *start = tolower(*start);
    start++;
  }

  // Return the sanitized URL
  url = start;
}

int main() {
  char url[MAX_URL_LENGTH] = "This is a URL with some invalid characters!%#$%&*";

  sanitize_url(url);

  printf("Sanitized URL: %s\n", url);

  return 0;
}