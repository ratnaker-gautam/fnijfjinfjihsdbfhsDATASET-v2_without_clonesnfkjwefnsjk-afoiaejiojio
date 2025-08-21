//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: calm
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 255

void sanitize_url(char *url) {
  char *p = url;
  char *q = url;
  char *r = url;

  // Strip leading and trailing spaces
  while (*p && isspace(*p)) {
    p++;
  }
  while (*r && isspace(*r)) {
    r--;
  }

  // Convert uppercase letters to lowercase
  for (; *q = *p; p++) {
    if (isupper(*q)) {
      *q = tolower(*q);
    }
  }

  // Remove invalid characters
  while (*p) {
    if (!isalnum(*p) && *p != '.' && *p != '-' && *p != '_') {
      p++;
    } else {
      q++;
    }
  }

  // Copy sanitized URL to original pointer
  memcpy(url, q, r - url + 1);

  // Null-terminate the string
  *r = '\0';
}

int main() {
  char url[MAX_URL_LENGTH] = "Example URL with!special characters$";

  sanitize_url(url);

  printf("Sanitized URL: %s\n", url);

  return 0;
}