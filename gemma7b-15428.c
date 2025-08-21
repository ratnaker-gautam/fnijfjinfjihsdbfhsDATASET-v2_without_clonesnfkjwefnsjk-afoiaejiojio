//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: optimized
#include <stdio.h>
#include <string.h>

#define MAX_URL_LENGTH 255

char* sanitize_url(char* url) {
  char* sanitized_url = malloc(MAX_URL_LENGTH);
  if (sanitized_url == NULL) {
    return NULL;
  }

  // Remove unnecessary characters
  char* ptr = url;
  char* dst = sanitized_url;
  while (*ptr) {
    if (*ptr >= 'a' && *ptr <= 'z') {
      *dst = *ptr;
      dst++;
    } else if (*ptr >= 'A' && *ptr <= 'Z') {
      *dst = *ptr;
      dst++;
    } else if (*ptr >= '0' && *ptr <= '9') {
      *dst = *ptr;
      dst++;
    } else if (*ptr == '/' || *ptr == '\\' || *ptr == '?') {
      *dst = *ptr;
      dst++;
    } else if (*ptr == '#') {
      break;
    }
    ptr++;
  }

  // Null terminate the sanitized URL
  *dst = '\0';

  return sanitized_url;
}

int main() {
  char* url = "This is a sample URL with special characters!$/?#";
  char* sanitized_url = sanitize_url(url);

  printf("Original URL: %s\n", url);
  printf("Sanitized URL: %s\n", sanitized_url);

  free(sanitized_url);

  return 0;
}