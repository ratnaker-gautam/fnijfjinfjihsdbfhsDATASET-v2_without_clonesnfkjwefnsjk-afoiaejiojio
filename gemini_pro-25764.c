//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Our trusty URL sanitizer!
char *sanitize_url(char *url) {
  // Allocate a new string for the sanitized URL.
  char *sanitized_url = malloc(strlen(url) + 1);
  if (!sanitized_url) {
    // Uh-oh, we couldn't allocate memory!
    return NULL;
  }

  // Copy the URL into the sanitized version.
  strcpy(sanitized_url, url);

  // Time to zap all those naughty characters!
  size_t url_length = strlen(url);
  for (size_t i = 0; i < url_length; ++i) {
    char c = url[i];
    if (!isalnum(c) && c != '.' && c != '-' && c != '_' && c != '~') {
      sanitized_url[i] = '%';
      sprintf(sanitized_url + i + 1, "%02X", c);
      i += 2;
    }
  }

  // Hooray, we've sanitized the URL!
  return sanitized_url;
}

int main() {
  // Get the URL to sanitize from the user.
  printf("Enter the URL you want to sanitize: ");
  char url[256];
  fgets(url, sizeof(url), stdin);

  // Remove the newline character from the URL.
  url[strcspn(url, "\n")] = '\0';

  // Sanitize the URL!
  char *sanitized_url = sanitize_url(url);
  if (!sanitized_url) {
    // Oh no, we couldn't sanitize the URL!
    printf("Sorry, couldn't sanitize the URL!\n");
    return EXIT_FAILURE;
  }

  // Print the sanitized URL.
  printf("Sanitized URL: %s\n", sanitized_url);

  // Free the memory allocated for the sanitized URL.
  free(sanitized_url);

  return EXIT_SUCCESS;
}