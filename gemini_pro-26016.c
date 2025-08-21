//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>

#define BUFF_SIZE 1024

// Regex pattern to match valid URL characters
const char *url_pattern = "^(https?://)?[\\w\\.\\-]+(:\\d{1,5})?(/[\\w\\.\\-_%\\?\\=#\\&]*)?$";

// Function to sanitize URL
int sanitize_url(char *url) {
  regex_t regex;
  int reti;

  // Compile the regex pattern
  reti = regcomp(&regex, url_pattern, REG_EXTENDED);
  if (reti) {
    fprintf(stderr, "Could not compile regex pattern: %s\n", strerror(reti));
    return -1;
  }

  // Match the URL against the regex pattern
  reti = regexec(&regex, url, 0, NULL, 0);
  if (reti == REG_NOMATCH) {
    fprintf(stderr, "Invalid URL: %s\n", url);
    return -1;
  }

  // Free the regex pattern
  regfree(&regex);

  // Sanitize the URL by replacing invalid characters with underscores
  for (char *p = url; *p != '\0'; p++) {
    if (!isalnum(*p) && !strchr(".-_~:/?#[]@!$&'()*+,;=", *p)) {
      *p = '_';
    }
  }

  return 0;
}

// Main function
int main() {
  char url[BUFF_SIZE];
  int reti;

  // Get the URL from the user
  printf("Enter URL to sanitize: ");
  fgets(url, BUFF_SIZE, stdin);

  // Sanitize the URL
  reti = sanitize_url(url);
  if (reti) {
    fprintf(stderr, "Error sanitizing URL: %s\n", strerror(reti));
    return -1;
  }

  // Print the sanitized URL
  printf("Sanitized URL: %s\n", url);

  return 0;
}