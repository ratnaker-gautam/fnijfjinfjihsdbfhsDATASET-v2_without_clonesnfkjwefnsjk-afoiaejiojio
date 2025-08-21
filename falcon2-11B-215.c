//Falcon2-11B DATASET v1.0 Category: Building a HTTP Client ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

void print_curl_result(CURLcode result, const char *url, const char *request_method, const char *post_fields, size_t post_field_size, size_t *num_bytes, char *output, size_t output_size);

int main() {
  CURL *curl;
  CURLcode res;
  size_t num_bytes;
  char output[1000];
  size_t output_size = sizeof(output);

  // Set up the curl handle
  curl = curl_easy_init();
  if(curl) {
    // Set the URL and request method
    curl_easy_setopt(curl, CURLOPT_URL, "http://example.com");
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, "name=John&age=30");
    curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, 12);

    // Set the callback function for receiving the response
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, print_curl_result);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, output);

    // Perform the request
    res = curl_easy_perform(curl);

    // Check for errors
    if(res!= CURLE_OK) {
      fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
      return 1;
    }

    // Clean up
    curl_easy_cleanup(curl);
  }

  return 0;
}

// Function to print the curl result
void print_curl_result(CURLcode result, const char *url, const char *request_method, const char *post_fields, size_t post_field_size, size_t *num_bytes, char *output, size_t output_size) {
  if(result == CURLE_OK) {
    printf("Success: %s %s %s\n", url, request_method, post_fields);
    *num_bytes = output_size;
    return;
  }

  printf("Error: %s\n", curl_easy_strerror(result));
  *num_bytes = 0;
}