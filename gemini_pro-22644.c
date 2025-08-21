//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: excited
#include <curl/curl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LENGTH 2048

int main(int argc, char *argv[]) {
  CURL *curl;
  CURLcode res;

  // Welcome the user to the URL Sanitizer Extravaganza!
  printf("Greetings, URL Sanitizer Enthusiasts!\n");
  printf("Prepare to witness the magical transformation of raw URLs into pristine pearls!\n\n");

  // Check if we have a URL to sanitize
  if (argc < 2) {
    printf("Oops! You forgot to provide a URL to sanitize.\n");
    printf("Usage: %s <URL>\n", argv[0]);
    return EXIT_FAILURE;
  }

  // Allocate memory for the sanitized URL
  char *sanitizedUrl = (char *)malloc(MAX_URL_LENGTH);
  if (!sanitizedUrl) {
    printf("Oh no! Couldn't allocate memory for the sanitized URL. Exiting...\n");
    return EXIT_FAILURE;
  }

  // Initialize the URL sanitizer
  curl = curl_easy_init();
  if (!curl) {
    printf("Eeek! Couldn't initialize the URL sanitizer. Exiting...\n");
    free(sanitizedUrl);
    return EXIT_FAILURE;
  }

  // Set the URL to be sanitized
  res = curl_easy_setopt(curl, CURLOPT_URL, argv[1]);
  if (res != CURLE_OK) {
    printf("Oops! Couldn't set the URL to be sanitized. Error: %s\n", curl_easy_strerror(res));
    curl_easy_cleanup(curl);
    free(sanitizedUrl);
    return EXIT_FAILURE;
  }

  // Perform the URL sanitization
  res = curl_easy_perform(curl);
  if (res != CURLE_OK) {
    printf("Oh no! Couldn't sanitize the URL. Error: %s\n", curl_easy_strerror(res));
    curl_easy_cleanup(curl);
    free(sanitizedUrl);
    return EXIT_FAILURE;
  }

  // Get the sanitized URL
  res = curl_easy_getinfo(curl, CURLINFO_EFFECTIVE_URL, &sanitizedUrl);
  if (res != CURLE_OK) {
    printf("Oops! Couldn't get the sanitized URL. Error: %s\n", curl_easy_strerror(res));
    curl_easy_cleanup(curl);
    free(sanitizedUrl);
    return EXIT_FAILURE;
  }

  // Display the sanitized URL
  printf("Ta-da! Your sanitized URL is: %s\n", sanitizedUrl);

  // Clean up
  curl_easy_cleanup(curl);
  free(sanitizedUrl);

  // Bid farewell to the user
  printf("Thank you for using the URL Sanitizer Extravaganza! Safe URL surfing to all!\n");

  return EXIT_SUCCESS;
}