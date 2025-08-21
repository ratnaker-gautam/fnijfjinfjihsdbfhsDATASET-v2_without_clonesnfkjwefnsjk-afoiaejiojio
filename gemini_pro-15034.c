//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Custom data structure to hold the response
struct Response {
  char *data;
  size_t size;
};

// Callback function to write the response data
static size_t write_callback(char *ptr, size_t size, size_t nmemb, void *userdata) {
  struct Response *res = (struct Response *)userdata;
  size_t totalsize = size * nmemb;

  // Reallocate the buffer if needed
  res->data = realloc(res->data, res->size + totalsize + 1);

  // Append the new data to the buffer
  memcpy(res->data + res->size, ptr, totalsize);

  // Update the size
  res->size += totalsize;

  // Add the null terminator
  res->data[res->size] = '\0';

  return totalsize;
}

int main(int argc, char *argv[]) {
  // Initialize the curl library
  curl_global_init(CURL_GLOBAL_ALL);

  // Create a new curl handle
  CURL *curl = curl_easy_init();

  // Set the URL to fetch
  curl_easy_setopt(curl, CURLOPT_URL, "https://example.com");

  // Set the write callback function
  struct Response res = { NULL, 0 };
  curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);

  // Set the userdata for the write callback
  curl_easy_setopt(curl, CURLOPT_WRITEDATA, &res);

  // Enable SSL verification
  curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 1);

  // Set the user agent
  curl_easy_setopt(curl, CURLOPT_USERAGENT,
                  "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/91.0.4472.124 Safari/537.36");

  // Set the timeout
  curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10);

  // Perform the request
  CURLcode res_code = curl_easy_perform(curl);

  // Check the return code
  if (res_code != CURLE_OK) {
    fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res_code));
    return EXIT_FAILURE;
  }

  // Get the response code
  long response_code;
  curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);

  // Print the response code
  printf("Response code: %ld\n", response_code);

  // Print the response data (decoded)
  if (response_code == 200) {
    printf("Response data:\n");
    printf("%s\n", res.data);
  } else {
    printf("Error in response");
  }

  // Cleanup the response data
  free(res.data);

  // Cleanup the curl handle
  curl_easy_cleanup(curl);

  // Cleanup the curl library
  curl_global_cleanup();

  return EXIT_SUCCESS;
}