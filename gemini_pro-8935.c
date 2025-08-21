//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: future-proof
#include <curl/curl.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#define MAX_RESPONSE_SIZE 1024

struct curl_buffer {
  char *data;
  size_t size;
};

size_t curl_callback(char *buffer, size_t size, size_t nmemb, void *userp) {
  struct curl_buffer *buf = (struct curl_buffer *)userp;
  size_t total_size = size * nmemb;

  if (buf->size + total_size > MAX_RESPONSE_SIZE) {
    fprintf(stderr, "Response size exceeded maximum allowed size\n");
    return 0;
  }

  buf->data = realloc(buf->data, buf->size + total_size);
  if (!buf->data) {
    fprintf(stderr, "Failed to allocate memory for response buffer\n");
    return 0;
  }

  memcpy(buf->data + buf->size, buffer, total_size);
  buf->size += total_size;

  return total_size;
}

int main(int argc, char *argv[]) {
  CURL *curl;
  CURLcode res;

  if (argc < 2) {
    fprintf(stderr, "Usage: %s <url>\n", argv[0]);
    return EXIT_FAILURE;
  }

  curl = curl_easy_init();
  if (!curl) {
    fprintf(stderr, "Failed to initialize cURL\n");
    return EXIT_FAILURE;
  }

  struct curl_buffer response = {0, 0};
  curl_easy_setopt(curl, CURLOPT_URL, argv[1]);
  curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, curl_callback);
  curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

  res = curl_easy_perform(curl);
  if (res != CURLE_OK) {
    fprintf(stderr, "Failed to perform cURL request: %s\n", curl_easy_strerror(res));
    curl_easy_cleanup(curl);
    return EXIT_FAILURE;
  }

  curl_easy_cleanup(curl);

  printf("Response:\n%s\n", response.data);
  free(response.data);

  return EXIT_SUCCESS;
}