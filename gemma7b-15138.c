//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 255

void sanitize_url(char *url) {
  char *p = url;
  char *q = url;

  // Remove leading and trailing spaces
  while (*p && isspace(*p)) {
    p++;
  }
  while (*q && isspace(*q)) {
    q--;
  }

  // Convert uppercase letters to lowercase
  while (*p) {
    *p = tolower(*p);
  }

  // Remove special characters
  const char *special_chars = "<>\\^=|[]{}";
  char *r = strpbrk(p, special_chars);
  while (r) {
    *r = '_';
    r = strpbrk(r + 1, special_chars);
  }

  // Normalize percent-encoded characters
  char *encoded_chars = "%[a-zA-Z0-9]+";
  r = strstr(p, encoded_chars);
  while (r) {
    char *start = r - 3;
    int percent_value = atoi(start);
    char decoded_char = (char)percent_value;
    memcpy(start, &decoded_char, 1);
    r = strstr(r + 1, encoded_chars);
  }

  // Trim trailing spaces
  while (*q && isspace(*q)) {
    q--;
  }

  // Copy sanitized URL to original buffer
  memcpy(url, q + 1, strlen(q + 1) + 1);
}

int main() {
  char url[MAX_URL_LENGTH] = "This is an example URL with special characters and percent-encoded characters.";
  sanitize_url(url);
  printf("%s\n", url);

  return 0;
}