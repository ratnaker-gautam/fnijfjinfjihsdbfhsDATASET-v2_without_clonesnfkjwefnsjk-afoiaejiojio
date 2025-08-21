//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Function to check if a website is up
int check_website(char *url) {
  CURL *curl;
  CURLcode res;

  // Initialize CURL
  curl = curl_easy_init();
  if (!curl) {
    fprintf(stderr, "Error initializing CURL\n");
    return 1;
  }

  // Set URL to check
  curl_easy_setopt(curl, CURLOPT_URL, url);

  // Follow redirects
  curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1);

  // Set timeout
  curl_easy_setopt(curl, CURLOPT_TIMEOUT, 5);

  // Perform the request
  res = curl_easy_perform(curl);

  // Check for errors
  if (res != CURLE_OK) {
    fprintf(stderr, "Error performing request: %s\n", curl_easy_strerror(res));
    curl_easy_cleanup(curl);
    return 1;
  }

  // Get the response code
  long response_code;
  curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);

  // Clean up CURL
  curl_easy_cleanup(curl);

  // Check if the response code indicates success
  if (response_code != 200) {
    return 1;
  }

  return 0;
}

int main() {
  // Array of URLs to check
  char *urls[] = {
    "https://google.com",
    "https://stackoverflow.com",
    "https://github.com"
  };

  // Check each URL
  for (int i = 0; i < sizeof(urls) / sizeof(char *); i++) {
    int status = check_website(urls[i]);

    // Print the result
    if (status == 0) {
      printf("%s is up\n", urls[i]);
    } else {
      printf("%s is down\n", urls[i]);
    }
  }

  return 0;
}