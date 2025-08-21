//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: Cyberpunk
// Welcome to Night City, netrunner. In this sprawling metropolis, data is currency.
// But beware, the streets are crawling with hackers and malicious code. That's where I come in. I'm a URL sanitizer, and I'm here to keep your data safe from the neon-drenched cyber threats.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>

// Regex pattern to match valid URL schemes
#define URL_SCHEME_PATTERN "^(http|https|ftp):\\/\\/"

// Regex pattern to match valid characters in a URL
#define URL_VALID_CHAR_PATTERN "^[a-zA-Z0-9\\.\\-_~:/\\?#\\[\\]@!\\$&'\\(\\)]+$"

// Function to validate a URL scheme
int is_valid_url_scheme(char *scheme) {
  regex_t regex;
  int regex_status;

  // Compile the regex
  regex_status = regcomp(&regex, URL_SCHEME_PATTERN, REG_EXTENDED);
  if (regex_status != 0) {
    perror("Could not compile regex");
    return 0;
  }

  // Perform the regex match
  regex_status = regexec(&regex, scheme, 0, NULL, 0);
  if (regex_status == REG_NOMATCH) {
    return 0;
  }

  // Cleanup
  regfree(&regex);
  return 1;
}

// Function to validate a URL
int is_valid_url(char *url) {
  char scheme[32];
  char *host, *path, *query, *fragment;
  int scheme_length, host_length, path_length, query_length, fragment_length;

  // Extract the scheme
  scheme_length = strcspn(url, ":");
  if (scheme_length == 0) {
    return 0;
  }
  strncpy(scheme, url, scheme_length);
  scheme[scheme_length] = '\0';

  // Validate the scheme
  if (!is_valid_url_scheme(scheme)) {
    return 0;
  }

  // Extract the host
  host = url + scheme_length + 3;
  host_length = strcspn(host, "/");
  if (host_length == 0) {
    return 0;
  }

  // Extract the path
  path = host + host_length;
  path_length = strcspn(path, "?");
  if (path_length == 0) {
    path_length = strlen(path);
  }

  // Extract the query
  query = path + path_length;
  query_length = strcspn(query, "#");
  if (query_length == 0) {
    query_length = strlen(query);
  }

  // Extract the fragment
  fragment = query + query_length;
  fragment_length = strlen(fragment);

  // Validate the host
  if (host_length == 0 || strlen(host) > 255) {
    return 0;
  }

  // Validate the path
  if (path_length == 0 || strlen(path) > 2048) {
    return 0;
  }

  // Validate the query
  if (query_length > 2048) {
    return 0;
  }

  // Validate the fragment
  if (fragment_length > 2048) {
    return 0;
  }

  // Check for invalid characters
  if (!regexec(URL_VALID_CHAR_PATTERN, url, 0, NULL, 0)) {
    return 0;
  }

  return 1;
}

// Function to sanitize a URL
char *sanitize_url(char *url) {
  char *sanitized_url = malloc(strlen(url) + 1);
  int i, j;

  for (i = 0, j = 0; url[i] != '\0'; i++) {
    if (regexec(URL_VALID_CHAR_PATTERN, url + i, 0, NULL, 0)) {
      sanitized_url[j++] = url[i];
    }
  }

  sanitized_url[j] = '\0';
  return sanitized_url;
}

// Main function
int main() {
  char *url = "http://www.example.com/path/to/file.html?query=string#fragment";

  if (is_valid_url(url)) {
    printf("The URL is valid.\n");
  } else {
    printf("The URL is invalid.\n");
  }

  char *sanitized_url = sanitize_url(url);
  printf("The sanitized URL is: %s\n", sanitized_url);

  free(sanitized_url);
  return 0;
}