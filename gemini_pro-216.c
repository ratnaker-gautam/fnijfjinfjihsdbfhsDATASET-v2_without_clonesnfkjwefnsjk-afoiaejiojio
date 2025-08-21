//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Custom error handling function
void my_error_handler(CURLcode res, const char *url) {
  fprintf(stderr, "Error: %s for URL: %s\n", curl_easy_strerror(res), url);
}

// Custom URL sanitizer function
CURLcode my_url_sanitizer(char *url) {
  // Check for invalid characters in the URL
  char *invalid_chars = "<>\"'&";
  for (char *c = url; *c != '\0'; c++) {
    if (strchr(invalid_chars, *c) != NULL) {
      return CURLE_URL_MALFORMAT;
    }
  }

  // Check for spaces in the URL
  if (strchr(url, ' ') != NULL) {
    return CURLE_URL_MALFORMAT;
  }

  // Check for non-ASCII characters in the URL
  for (char *c = url; *c != '\0'; c++) {
    if (*c > 127) {
      return CURLE_URL_MALFORMAT;
    }
  }

  // If the URL passes all the checks, return CURLE_OK
  return CURLE_OK;
}

int main(int argc, char *argv[]) {
  // Initialize the CURL library
  curl_global_init(CURL_GLOBAL_ALL);

  // Create a new CURL handle
  CURL *curl = curl_easy_init();

  // Set the URL to fetch
  char *url = "https://example.com/";

  // Sanitize the URL
  CURLcode res = my_url_sanitizer(url);
  if (res != CURLE_OK) {
    my_error_handler(res, url);
    curl_easy_cleanup(curl);
    curl_global_cleanup();
    return 1;
  }

  // Set the URL to the sanitized version
  curl_easy_setopt(curl, CURLOPT_URL, url);

  // Perform the request
  res = curl_easy_perform(curl);
  if (res != CURLE_OK) {
    my_error_handler(res, url);
    curl_easy_cleanup(curl);
    curl_global_cleanup();
    return 1;
  }

  // Get the response code
  long response_code;
  curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);

  // Print the response code
  printf("Response code: %ld\n", response_code);

  // Cleanup
  curl_easy_cleanup(curl);
  curl_global_cleanup();

  return 0;
}