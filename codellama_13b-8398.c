//Code Llama-13B DATASET v1.0 Category: URL Sanitizer ; Style: single-threaded
// URL sanitizer program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LENGTH 1000

int main(void) {
  char url[MAX_URL_LENGTH];
  char sanitized_url[MAX_URL_LENGTH];

  // Get the user input
  printf("Enter the URL to be sanitized: ");
  fgets(url, MAX_URL_LENGTH, stdin);

  // Remove any whitespace characters from the beginning and end of the string
  trim_whitespace(url, sanitized_url);

  // Remove any non-alphanumeric characters from the string
  remove_non_alphanumeric(sanitized_url, sanitized_url);

  // Remove any leading or trailing slashes from the string
  remove_leading_trailing_slashes(sanitized_url, sanitized_url);

  // Print the sanitized URL
  printf("Sanitized URL: %s\n", sanitized_url);

  return 0;
}

void trim_whitespace(char *str, char *result) {
  int start = 0;
  int end = strlen(str) - 1;

  while (str[start] == ' ' && start < end) {
    start++;
  }

  while (str[end] == ' ' && end > start) {
    end--;
  }

  int len = end - start + 1;

  strncpy(result, str + start, len);
  result[len] = '\0';
}

void remove_non_alphanumeric(char *str, char *result) {
  int len = strlen(str);
  int j = 0;

  for (int i = 0; i < len; i++) {
    if (isalnum(str[i])) {
      result[j] = str[i];
      j++;
    }
  }

  result[j] = '\0';
}

void remove_leading_trailing_slashes(char *str, char *result) {
  int len = strlen(str);

  if (str[0] == '/' && str[1] != '/') {
    strcpy(result, str + 1);
  } else if (str[len - 1] == '/' && str[len - 2] != '/') {
    strncpy(result, str, len - 1);
  } else {
    strcpy(result, str);
  }
}