//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Custom data structure to hold the response data
typedef struct {
  char *buffer;
  size_t size;
} ResponseData;

// Callback function to handle the response data
size_t write_callback(void *ptr, size_t size, size_t nmemb, ResponseData *data) {
  // Calculate the total size of the data
  size_t total_size = size * nmemb;

  // Allocate memory for the data
  char *new_buffer = realloc(data->buffer, data->size + total_size + 1);
  if (new_buffer == NULL) {
    return 0;  // Out of memory
  }

  // Copy the data into the buffer
  memcpy(new_buffer + data->size, ptr, total_size);
  data->buffer = new_buffer;

  // Increment the size of the data
  data->size += total_size;

  // Null-terminate the buffer
  data->buffer[data->size] = '\0';

  // Return the size of the data
  return total_size;
}

int main(int argc, char **argv) {
  // Check if the URL was provided
  if (argc != 2) {
    printf("Usage: %s URL\n", argv[0]);
    return 1;
  }

  // Initialize the CURL library
  curl_global_init(CURL_GLOBAL_ALL);

  // Create a new CURL handle
  CURL *curl = curl_easy_init();
  if (curl == NULL) {
    printf("Failed to create CURL handle\n");
    return 1;
  }

  // Set the URL to fetch
  curl_easy_setopt(curl, CURLOPT_URL, argv[1]);

  // Set the callback function to handle the response data
  ResponseData response_data = { NULL, 0 };
  curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
  curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response_data);

  // Perform the request
  CURLcode res = curl_easy_perform(curl);
  if (res != CURLE_OK) {
    printf("Failed to perform request: %s\n", curl_easy_strerror(res));
    return 1;
  }

  // Get the HTTP response code
  long response_code;
  curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);

  // Print the HTTP response code
  printf("HTTP response code: %ld\n", response_code);

  // Print the response body
  printf("Response body:\n%s", response_data.buffer);

  // Cleanup the CURL handle
  curl_easy_cleanup(curl);

  // Cleanup the CURL library
  curl_global_cleanup();

  // Free the allocated memory
  free(response_data.buffer);

  return 0;
}