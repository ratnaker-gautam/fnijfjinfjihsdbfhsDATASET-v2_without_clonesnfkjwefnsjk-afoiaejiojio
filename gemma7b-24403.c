//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

void sanitize_url(char *url) {
  char *p = url;
  char *q = url;

  // Normalize whitespace
  while (*p) {
    if (isspace(*p)) {
      *p = '_';
    } else if (*p == '+') {
      *p = ' ';
    }
    p++;
  }

  // Remove invalid characters
  while (*q) {
    if (!isalnum(*q) && *q != '-' && *q != '_') {
      *q = '\0';
    } else {
      q++;
    }
  }

  // Standardize case
  char upper[MAX_URL_LENGTH];
  char lower[MAX_URL_LENGTH];
  strcpy(upper, url);
  strcpy(lower, url);
  for (p = upper; *p; p++) {
    *p = toupper(*p);
  }
  for (p = lower; *p; p++) {
    *p = tolower(*p);
  }

  // Return sanitized URL
  snprintf(url, MAX_URL_LENGTH, "%s", lower);
}

int main() {
  char url[MAX_URL_LENGTH] = "This is a sample URL with lots of special characters!%20$#!";

  sanitize_url(url);

  printf("Sanitized URL: %s\n", url);

  return 0;
}