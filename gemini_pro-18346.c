//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define URL_MAX_LEN 1024

void sanitize_url(char *url) {
  int i, j, k;
  char c, prev_c;

  // Trim leading and trailing spaces
  i = 0;
  while (url[i] == ' ') i++;
  j = strlen(url) - 1;
  while (j >= 0 && url[j] == ' ') j--;
  if (i > j) {
    url[0] = '\0';
    return;
  }

  // Remove duplicate slashes
  k = 0;
  prev_c = '\0';
  for (i = i; i <= j; i++) {
    c = url[i];
    if (!(c == '/' && prev_c == '/')) url[k++] = c;
    prev_c = c;
  }
  url[k] = '\0';

  // Remove dot segments
  k = 0;
  for (i = 0; i < k; i++) {
    if (url[i] == '.' && url[i + 1] == '.' && (i == 0 || url[i - 1] == '/')) {
      // Remove current and next characters
      memmove(&url[i], &url[i + 2], j - i + 1);
      j -= 2;
      k -= 2;
    } else if (url[i] == '.' && url[i + 1] == '/' && (i == 0 || url[i - 1] == '/')) {
      // Remove current character
      memmove(&url[i], &url[i + 1], j - i + 1);
      j--;
      k--;
    } else {
      k++;
    }
  }

  // Remove trailing slash
  if (url[j] == '/') url[j] = '\0';
}

int main(int argc, char *argv[]) {
  char url[URL_MAX_LEN];

  printf("Enter the URL you wish to sanitize: ");
  fgets(url, URL_MAX_LEN, stdin);

  sanitize_url(url);

  printf("The sanitized URL is: %s\n", url);

  return 0;
}