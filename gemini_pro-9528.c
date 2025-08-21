//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <curl/curl.h>

// Function to check the status of a website
int check_website(char *url) {
  CURL *curl;
  CURLcode res;

  // Initialize CURL
  curl = curl_easy_init();
  if (curl == NULL) {
    return -1;
  }

  // Set the URL to check
  curl_easy_setopt(curl, CURLOPT_URL, url);

  // Set the timeout
  curl_easy_setopt(curl, CURLOPT_TIMEOUT, 5);

  // Set the user agent
  curl_easy_setopt(curl, CURLOPT_USERAGENT, "Website Uptime Monitor");

  // Perform the request
  res = curl_easy_perform(curl);

  // Check the response code
  long response_code;
  curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);

  // Clean up CURL
  curl_easy_cleanup(curl);

  // Return the response code
  return response_code;
}

int main() {
  // The website to check
  char *url = "https://example.com";

  // Check the status of the website
  int response_code = check_website(url);

  // Print the response code
  printf("Response code: %d\n", response_code);

  // Check if the website is up
  if (response_code == 200) {
    printf("Website is up!\n");
  } else {
    printf("Website is down!\n");
  }

  return 0;
}