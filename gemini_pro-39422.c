//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: modular
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Custom URL sanitization function
char *sanitize_url(const char *url) {
  // Check for invalid or empty URL
  if (url == NULL || strlen(url) == 0) {
    return NULL;
  }

  // Allocate memory for the sanitized URL
  char *sanitized_url = malloc(strlen(url) + 1);
  if (sanitized_url == NULL) {
    return NULL;
  }

  // Copy the original URL into the sanitized version
  strcpy(sanitized_url, url);

  // Iterate over each character in the URL
  for (int i = 0; i < strlen(sanitized_url); i++) {
    char c = sanitized_url[i];

    // Check if the character is valid
    if (isalnum(c) || c == '.' || c == '/' || c == '-' || c == '_') {
      continue;
    }

    // Replace invalid characters with underscores
    sanitized_url[i] = '_';
  }

  // Return the sanitized URL
  return sanitized_url;
}

// Main program
int main() {
  // Initialize the input and sanitized URLs
  char *input_url = "https://example.com/path/to/page?query=string";
  char *sanitized_url = sanitize_url(input_url);

  // Print the sanitized URL
  printf("Sanitized URL: %s\n", sanitized_url);

  // Free the allocated memory
  free(sanitized_url);

  return 0;
}