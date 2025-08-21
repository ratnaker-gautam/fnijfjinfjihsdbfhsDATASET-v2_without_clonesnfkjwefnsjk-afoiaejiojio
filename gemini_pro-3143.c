//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_URL_LENGTH 2048

// Function to check if a character is valid in a URL
bool is_valid_url_char(char c) {
  return isalnum(c) || c == '.' || c == '-' || c == '_' || c == '~';
}

// Function to sanitize a URL
char *sanitize_url(char *url) {
  // Allocate a new buffer for the sanitized URL
  char *sanitized_url = malloc(MAX_URL_LENGTH);
  if (sanitized_url == NULL) {
    return NULL;
  }

  // Initialize the sanitized URL to empty
  *sanitized_url = '\0';

  // Iterate over the characters in the URL
  for (char *p = url; *p != '\0'; p++) {
    // Check if the character is valid
    if (is_valid_url_char(*p)) {
      // Append the character to the sanitized URL
      strncat(sanitized_url, p, 1);
    }
  }

  // Return the sanitized URL
  return sanitized_url;
}

// Function to test the URL sanitizer
int main() {
  // Define a test URL
  char *url = "https://www.example.com/path/to/file.php?query=string";

  // Sanitize the URL
  char *sanitized_url = sanitize_url(url);

  // Print the sanitized URL
  printf("Sanitized URL: %s\n", sanitized_url);

  // Free the memory allocated for the sanitized URL
  free(sanitized_url);

  return 0;
}