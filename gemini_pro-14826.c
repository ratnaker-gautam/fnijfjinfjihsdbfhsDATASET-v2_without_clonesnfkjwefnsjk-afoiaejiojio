//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Romeo and Juliet inspired URL sanitizer
// Wherefore art thou, URL Sanitizer?
char *sanitize_url(const char *url) {
  // Tybalt, the URL sanitizer
  char *sanitized_url = malloc(strlen(url) + 1);
  strcpy(sanitized_url, url);

  // Remove any leading or trailing whitespace
  while (*sanitized_url == ' ')
    sanitized_url++;
  while (sanitized_url[strlen(sanitized_url) - 1] == ' ')
    sanitized_url[strlen(sanitized_url) - 1] = '\0';

  // Replace any spaces with %20
  for (char *c = sanitized_url; *c != '\0'; c++) {
    if (*c == ' ')
      *c = '%';
  }

  // Return the sanitized URL
  return sanitized_url;
}

int main(void) {
  // Initialize our star-crossed lovers
  char *url1 = "https://www.example.com/path/to/file.html";
  char *url2 = " https://www.example.com/path/to/file.html ";
  char *url3 = "https://www.example.com/path/to/file.html?query=param";

  // Ask Tybalt to help us
  char *sanitized_url1 = sanitize_url(url1);
  char *sanitized_url2 = sanitize_url(url2);
  char *sanitized_url3 = sanitize_url(url3);

  // Print the sanitized URLs
  printf("Original URL: %s\n", url1);
  printf("Sanitized URL: %s\n", sanitized_url1);
  printf("\nOriginal URL: %s\n", url2);
  printf("Sanitized URL: %s\n", sanitized_url2);
  printf("\nOriginal URL: %s\n", url3);
  printf("Sanitized URL: %s\n", sanitized_url3);

  // Free the memory we allocated for the sanitized URLs
  free(sanitized_url1);
  free(sanitized_url2);
  free(sanitized_url3);

  return 0;
}