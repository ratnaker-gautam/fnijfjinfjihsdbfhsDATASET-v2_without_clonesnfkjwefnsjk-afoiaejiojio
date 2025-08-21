//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

struct curl_buffer {
  char *data;
  size_t size;
};

size_t write_callback(void *ptr, size_t size, size_t nmemb, void *user_data) {
  struct curl_buffer *buffer = (struct curl_buffer *)user_data;
  size_t total_size = size * nmemb;

  buffer->data = realloc(buffer->data, buffer->size + total_size);
  memcpy(buffer->data + buffer->size, ptr, total_size);
  buffer->size += total_size;

  return total_size;
}

int main(int argc, char **argv) {
  char *url = argv[1];
  struct curl_buffer buffer;
  buffer.data = NULL;
  buffer.size = 0;

  CURL *curl = curl_easy_init();
  if (!curl) {
    fprintf(stderr, "Error initializing cURL\n");
    return EXIT_FAILURE;
  }

  curl_easy_setopt(curl, CURLOPT_URL, url);
  curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
  curl_easy_setopt(curl, CURLOPT_WRITEDATA, &buffer);

  CURLcode res = curl_easy_perform(curl);
  if (res != CURLE_OK) {
    fprintf(stderr, "Error performing cURL: %s\n", curl_easy_strerror(res));
    return EXIT_FAILURE;
  }

  printf("%s", buffer.data);
  free(buffer.data);

  curl_easy_cleanup(curl);

  return EXIT_SUCCESS;
}