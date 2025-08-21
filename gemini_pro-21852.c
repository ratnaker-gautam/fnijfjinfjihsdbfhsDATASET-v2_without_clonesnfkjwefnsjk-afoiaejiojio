//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: shocked
#include <curl/curl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The main function
int main(int argc, char *argv[]) {
  // Check if the user has provided a URL
  if (argc < 2) {
    printf("Usage: %s <URL>\n", argv[0]);
    return 1;
  }

  // The URL provided by the user
  char *url = argv[1];

  // Initialize the CURL library
  curl_global_init(CURL_GLOBAL_ALL);

  // Create a new CURL handle
  CURL *curl = curl_easy_init();

  // Set the URL to fetch
  curl_easy_setopt(curl, CURLOPT_URL, url);

  // Set the user agent
  curl_easy_setopt(curl, CURLOPT_USERAGENT, "My super cool user agent");

  // Set the timeout
  curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10);

  // Set the follow location option
  curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1);

  // Set the maximum number of redirects
  curl_easy_setopt(curl, CURLOPT_MAXREDIRS, 5);

  // Sanitize the URL
  char *sanitized_url = curl_easy_escape(curl, url, 0);

  // Check if the URL was sanitized successfully
  if (sanitized_url == NULL) {
    printf("Error: Failed to sanitize the URL.\n");
    curl_easy_cleanup(curl);
    curl_global_cleanup();
    return 1;
  }

  // Print the sanitized URL
  printf("Sanitized URL: %s\n", sanitized_url);

  // Free the sanitized URL
  curl_free(sanitized_url);

  // Perform the HTTP request
  CURLcode res = curl_easy_perform(curl);

  // Check if the HTTP request was successful
  if (res != CURLE_OK) {
    printf("Error: Failed to perform the HTTP request.\n");
    curl_easy_cleanup(curl);
    curl_global_cleanup();
    return 1;
  }

  // Get the HTTP response code
  long response_code;
  curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);

  // Print the HTTP response code
  printf("HTTP response code: %ld\n", response_code);

  // Get the HTTP response body
  char *response_body = NULL;
  curl_easy_getinfo(curl, CURLINFO_EFFECTIVE_URL, &response_body);

  // Print the HTTP response body
  printf("HTTP response body: %s\n", response_body);

  // Cleanup the CURL handle
  curl_easy_cleanup(curl);

  // Cleanup the CURL library
  curl_global_cleanup();

  return 0;
}