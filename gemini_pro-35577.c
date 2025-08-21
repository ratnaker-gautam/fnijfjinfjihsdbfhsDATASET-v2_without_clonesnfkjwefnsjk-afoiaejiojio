//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: curious
#include <curl/curl.h>
#include <stdio.h>
#include <stdlib.h>

// The "curious" part: a custom error handler that prints ASCII art
static void handle_error(CURL *curl, CURLcode code) {
  const char *error = curl_easy_strerror(code);
  printf("Oh no, something went wrong!\n");
  printf("Here's an ASCII representation of the error:\n");
  printf("                     _-----_\n");
  printf("                   _(       )_\n");
  printf("                 .' `--.....--' `.\n");
  printf("                /`-.   .-.   .-`\\\n");
  printf("               |  _`~-=-~`_  |  \n");
  printf("               |           |   |\n");
  printf("               '---.....---'     \n");
  printf("                    |     |       \n");
  printf("                    '-....-'        \n\n");
  printf("Error code: %d\n", code);
  printf("Error message: %s\n", error);
}

// A simple callback function to receive the response body
static size_t write_data(void *ptr, size_t size, size_t nmemb, void *stream) {
  FILE *file = (FILE *)stream;
  return fwrite(ptr, size, nmemb, file);
}

int main(int argc, char *argv[]) {
  // Check if a URL was provided
  if (argc < 2) {
    printf("Please provide a URL as the first argument.\n");
    return EXIT_FAILURE;
  }

  // Initialize the libcurl instance
  CURL *curl = curl_easy_init();
  if (!curl) {
    printf("Failed to initialize libcurl.\n");
    return EXIT_FAILURE;
  }

  // Set the error handler
  curl_easy_setopt(curl, CURLOPT_ERRORBUFFER, NULL);
  curl_easy_setopt(curl, CURLOPT_FAILONERROR, 1);
  curl_easy_setopt(curl, CURLOPT_VERBOSE, 1);
  curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);
  curl_easy_setopt(curl, CURLOPT_WRITEDATA, stdout);

  // Set the URL
  curl_easy_setopt(curl, CURLOPT_URL, argv[1]);

  // Perform the HTTP request
  CURLcode res = curl_easy_perform(curl);
  if (res != CURLE_OK) {
    printf("An error occurred while performing the request.\n");
    handle_error(curl, res);
    curl_easy_cleanup(curl);
    return EXIT_FAILURE;
  }

  // Cleanup the libcurl instance
  curl_easy_cleanup(curl);
  return EXIT_SUCCESS;
}