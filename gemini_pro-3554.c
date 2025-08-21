//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_SIZE 2048

// Define the allowed characters in a URL
const char *allowed_chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_.~/?#[]@!$&'()*+,;=:";

// Function to sanitize a URL
char *sanitize_url(char *url) {
  // Check if the URL is too long
  if (strlen(url) > MAX_URL_SIZE) {
    return NULL;
  }

  // Create a new buffer to store the sanitized URL
  char *sanitized_url = malloc(MAX_URL_SIZE);
  if (sanitized_url == NULL) {
    return NULL;
  }

  // Copy the first character of the URL to the sanitized URL
  sanitized_url[0] = url[0];

  // Loop through each character in the URL
  for (size_t i = 1; i < strlen(url); i++) {
    // Check if the character is allowed
    if (strchr(allowed_chars, url[i]) != NULL) {
      // If the character is allowed, append it to the sanitized URL
      strcat(sanitized_url, &url[i]);
    } else {
      // If the character is not allowed, replace it with an underscore
      strcat(sanitized_url, "_");
    }
  }

  // Return the sanitized URL
  return sanitized_url;
}

// Function to test the URL sanitizer
int main() {
  // Define a URL to be sanitized
  char *url = "https://www.example.com/path/to/file.html?query=string#fragment";

  // Sanitize the URL
  char *sanitized_url = sanitize_url(url);

  // Print the sanitized URL
  printf("Sanitized URL: %s\n", sanitized_url);

  // Free the memory allocated for the sanitized URL
  free(sanitized_url);

  return 0;
}