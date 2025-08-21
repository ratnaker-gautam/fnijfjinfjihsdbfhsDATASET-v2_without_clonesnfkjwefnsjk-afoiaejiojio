//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: rigorous
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Macros for defining the allowed characters in a URL
#define ALLOWED_ALPHABET "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ"
#define ALLOWED_DIGITS "0123456789"
#define ALLOWED_SYMBOLS "-_.~"
#define ALLOWED_PROTOCOLS "http,https,ftp,file"

// Function to check if a character is allowed in a URL
int is_allowed_character(char c) {
  return isalpha(c) || isdigit(c) || strchr(ALLOWED_SYMBOLS, c) != NULL;
}

// Function to check if a string is a valid URL protocol
int is_valid_protocol(char *protocol) {
  char **token;
  char *protocols = strtok_r(ALLOWED_PROTOCOLS, ",", &token);
  while (protocols != NULL) {
    if (strcmp(protocol, protocols) == 0) {
      return 1; // found a match in the protocols list
    }
    protocols = strtok_r(NULL, ",", &token);
  }
  return 0; // no match found
}

// Function to sanitize a URL
char *sanitize_url(char *url) {
  // Allocate memory for the sanitized URL
  char *sanitized_url = malloc(strlen(url) + 1);

  // Initialize the sanitized URL
  strcpy(sanitized_url, "");

  // Parse the URL
  char *protocol = strtok(url, ":");
  char *hostname = strtok(NULL, "/");
  char *path = strtok(NULL, "");

  // Check if the protocol is valid
  if (!is_valid_protocol(protocol)) {
    return NULL; // invalid protocol
  }

  // Sanitize the hostname and path
  char *current_char;
  for (current_char = hostname; *current_char != '\0'; current_char++) {
    if (!is_allowed_character(*current_char)) {
      *current_char = '_'; // replace invalid characters with underscores
    }
  }
  for (current_char = path; *current_char != '\0'; current_char++) {
    if (!is_allowed_character(*current_char)) {
      *current_char = '_'; // replace invalid characters with underscores
    }
  }

  // Reconstruct the sanitized URL
  strcpy(sanitized_url, protocol);
  strcat(sanitized_url, "://");
  strcat(sanitized_url, hostname);
  strcat(sanitized_url, path);

  // Return the sanitized URL
  return sanitized_url;
}

// Main function
int main() {
  // Define a test URL
  char *url = "http://example.com/path/to/file.html?query=string#fragment";

  // Sanitize the URL
  char *sanitized_url = sanitize_url(url);

  // Print the sanitized URL
  printf("Sanitized URL: %s\n", sanitized_url);

  // Free the allocated memory
  free(sanitized_url);

  return 0;
}