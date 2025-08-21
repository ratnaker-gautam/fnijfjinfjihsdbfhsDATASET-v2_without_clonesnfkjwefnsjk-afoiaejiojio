//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 255

void sanitize_url(char *url) {
  char *ptr = url;
  char *start = NULL;
  char *end = NULL;

  // Remove leading and trailing spaces
  while (isspace(*ptr)) {
    ptr++;
  }

  // Find the start of the URL
  while (!isalnum(*ptr) && *ptr) {
    ptr++;
  }

  // Find the end of the URL
  end = strchr(ptr, '/');
  if (end) {
    *end = '\0';
  }

  // Normalize the URL
  start = ptr;
  while (*ptr) {
    *ptr = tolower(*ptr);
    if (ptr == start && isspace(*ptr)) {
      *ptr = '\0';
    }
    ptr++;
  }

  // Copy the sanitized URL to the original string
  strcpy(url, start);
}

int main() {
  char url[MAX_URL_LENGTH];

  printf("Enter a URL: ");
  fgets(url, MAX_URL_LENGTH, stdin);

  sanitize_url(url);

  printf("Sanitized URL: %s\n", url);

  return 0;
}