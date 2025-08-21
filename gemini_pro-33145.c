//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// A callback function to handle the response from the server
size_t write_response(void *ptr, size_t size, size_t nmemb, void *stream) {
  // The size of the response is size * nmemb
  size_t total_size = size * nmemb;

  // Cast the stream variable to a FILE pointer
  FILE *file = (FILE *)stream;

  // Write the response to the file
  fwrite(ptr, size, nmemb, file);

  // Return the total size of the response
  return total_size;
}

int main(int argc, char *argv[]) {
  // Check if the user has provided a URL
  if (argc != 2) {
    printf("Usage: %s <URL>\n", argv[0]);
    return 1;
  }

  // Set the URL to send the request to
  char *url = argv[1];

  // Initialize the CURL library
  curl_global_init(CURL_GLOBAL_ALL);

  // Create a new CURL handle
  CURL *curl = curl_easy_init();

  // Set the URL to send the request to
  curl_easy_setopt(curl, CURLOPT_URL, url);

  // Set the callback function to handle the response
  curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_response);

  // Open a file to save the response to
  FILE *file = fopen("response.html", "wb");

  // Set the file to save the response to
  curl_easy_setopt(curl, CURLOPT_WRITEDATA, file);

  // Perform the request
  curl_easy_perform(curl);

  // Close the file
  fclose(file);

  // Cleanup the CURL handle
  curl_easy_cleanup(curl);

  // Cleanup the CURL library
  curl_global_cleanup();

  return 0;
}