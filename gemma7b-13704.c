//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LENGTH 255

void sanitize_url(char *url) {
  char *p = url;
  char *q = url;
  char ch;

  // Remove all spaces from the URL
  while ((ch = *p) != '\0') {
    if (ch == ' ') {
      *q = '\0';
      q++;
    } else {
      *q = ch;
      q++;
    }
    p++;
  }

  // Remove all special characters from the URL
  p = url;
  while ((ch = *p) != '\0') {
    if (ch < 'a' || ch > 'z') {
      *q = '\0';
      q++;
    } else {
      *q = ch;
      q++;
    }
    p++;
  }

  // Normalize the URL
  if (url[0] == '/') {
    url++;
  }

  // Return the sanitized URL
  return url;
}

int main() {
  char url[MAX_URL_LENGTH] = "This is a sample URL with spaces and special characters!";

  sanitize_url(url);

  printf("Sanitized URL: %s\n", url);

  return 0;
}