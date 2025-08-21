//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Custom sanitization function to prepare URLs in the post-apocalyptic wilderness
char *sanitize_url(const char *url) {
  size_t len = strlen(url);

  // Locate the last '/' character in the URL
  size_t slash_pos = strrchr(url, '/') - url;

  // Only sanitize URLs with a valid path
  if (slash_pos < 0 || slash_pos == len - 1) {
    fprintf(stderr, "Warning: Invalid URL: '%s'\n", url);
    return NULL;
  }

  // Create a new string to store the sanitized URL
  char *sanitized_url = malloc(len + 1);
  if (sanitized_url == NULL) {
    fprintf(stderr, "Error: Out of memory. Could not sanitize URL: '%s'\n", url);
    return NULL;
  }

  // Copy the pre-path portion of the URL (protocol, hostname, and port)
  memcpy(sanitized_url, url, slash_pos);
  sanitized_url[slash_pos] = '\0';

  // Remove any query parameters or fragments from the URL
  char *query_pos = strchr(sanitized_url, '?');
  if (query_pos != NULL) {
    *query_pos = '\0';
  } else {
    query_pos = strchr(sanitized_url, '#');
    if (query_pos != NULL) {
      *query_pos = '\0';
    }
  }

  // Return the sanitized URL
  return sanitized_url;
}

int main(int argc, char *argv[]) {
  char *url = "https://www.example.com/path/to/resource?query=parameter#fragment";
  CURL *curl = curl_easy_init();

  // Set the URL to be fetched
  char *sanitized_url = sanitize_url(url);
  if (sanitized_url == NULL) {
    return EXIT_FAILURE;
  }
  curl_easy_setopt(curl, CURLOPT_URL, sanitized_url);
  free(sanitized_url);

  // Perform the HTTP request and handle the response
  CURLcode res = curl_easy_perform(curl);
  if (res != CURLE_OK) {
    fprintf(stderr, "Error: Failed to fetch URL '%s': %s\n", url, curl_easy_strerror(res));
    return EXIT_FAILURE;
  }

  // Cleanup and exit
  curl_easy_cleanup(curl);
  return EXIT_SUCCESS;
}