//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LENGTH 255

char* sanitize_url(char* url) {
  char* sanitized_url = malloc(MAX_URL_LENGTH);
  int i = 0;

  // Remove all special characters
  for (; url[i] != '\0'; i++) {
    if (!((url[i] >= 'a' && url[i] <= 'z') || (url[i] >= 'A' && url[i] <= 'Z') || (url[i] >= '0' && url[i] <= '9') || url[i] == '-') || url[i] == '_') {
      url[i] = '_';
    }
  }

  // Replace all consecutive underscores with a single underscore
  for (i = 0; url[i] != '\0'; i++) {
    if (url[i] == '_' && url[i + 1] == '_') {
      url[i] = '_';
    }
  }

  // Convert all uppercase letters to lowercase
  for (i = 0; url[i] != '\0'; i++) {
    if (url[i] >= 'A' && url[i] <= 'Z') {
      url[i] += 32;
    }
  }

  // Trim leading and trailing whitespace
  while (url[0] == ' ' && url[0] != '\0') {
    memmove(sanitized_url, url + 1, MAX_URL_LENGTH - 1);
    url = sanitized_url;
  }
  while (url[strlen(url) - 1] == ' ' && url[strlen(url) - 1] != '\0') {
    url[strlen(url) - 1] = '\0';
  }

  // Return the sanitized URL
  return sanitized_url;
}

int main() {
  char* url = "This is a sample URL with special characters!?!?!#$%^&*()";
  char* sanitized_url = sanitize_url(url);

  printf("Sanitized URL: %s\n", sanitized_url);

  free(sanitized_url);

  return 0;
}