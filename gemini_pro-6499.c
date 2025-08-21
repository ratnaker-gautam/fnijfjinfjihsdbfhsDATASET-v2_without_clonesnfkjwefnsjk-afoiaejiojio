//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: ephemeral
#include <curl/curl.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024  // The size of the buffer to use for reading the response body

int main() {
  // Initialize the libcurl library
  curl_global_init(CURL_GLOBAL_ALL);

  // Create a new curl session
  CURL *curl = curl_easy_init();

  // Set the URL of the request
  curl_easy_setopt(curl, CURLOPT_URL, "https://www.example.com");

  // Set a custom user agent for the request, otherwise curl uses the default string which can alert servers
  curl_easy_setopt(curl, CURLOPT_USERAGENT, "My Custom User Agent");

  // Set the HTTP method to use for the request
  curl_easy_setopt(curl, CURLOPT_HTTPGET, 1);

  // Set the timeout for the request
  curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);

  // Set the buffer to use for reading the response body
  char buffer[BUFFER_SIZE] = {0};
  curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, fwrite);
  curl_easy_setopt(curl, CURLOPT_WRITEDATA, buffer);

  // Perform the request
  CURLcode res = curl_easy_perform(curl);

  // Check if the request was successful
  if (res != CURLE_OK) {
    fprintf(stderr, "An error occurred while sending the request: %s\n", curl_easy_strerror(res));
    return EXIT_FAILURE;
  }

  // Print the response body
  printf("%s", buffer);

  // Clean up the curl session
  curl_easy_cleanup(curl);

  // Clean up the libcurl library
  curl_global_cleanup();

  return EXIT_SUCCESS;
}