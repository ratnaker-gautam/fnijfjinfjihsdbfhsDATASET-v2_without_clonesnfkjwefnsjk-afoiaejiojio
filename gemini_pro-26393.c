//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define MAX_BUFFER_SIZE 4096

typedef struct {
  char *buffer;
  size_t size;
} response_t;

size_t write_callback(void *ptr, size_t size, size_t nmemb, void *userp) {
  response_t *response = (response_t *)userp;
  size_t new_size = response->size + size * nmemb;
  response->buffer = realloc(response->buffer, new_size + 1);
  if (!response->buffer) {
    return 0;
  }
  memcpy(response->buffer + response->size, ptr, size * nmemb);
  response->size = new_size;
  response->buffer[new_size] = '\0';
  return size * nmemb;
}

int main(int argc, char *argv[]) {
  if (argc != 3) {
    fprintf(stderr, "Usage: %s <URL> <output_file>\n", argv[0]);
    return EXIT_FAILURE;
  }

  CURL *curl = curl_easy_init();
  if (!curl) {
    fprintf(stderr, "curl_easy_init() failed\n");
    return EXIT_FAILURE;
  }

  curl_easy_setopt(curl, CURLOPT_URL, argv[1]);
  curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
  response_t response = {NULL, 0};
  curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
  curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
  CURLcode res = curl_easy_perform(curl);
  if (res != CURLE_OK) {
    fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
    curl_easy_cleanup(curl);
    return EXIT_FAILURE;
  }

  FILE *fp = fopen(argv[2], "w");
  if (!fp) {
    fprintf(stderr, "fopen() failed\n");
    curl_easy_cleanup(curl);
    return EXIT_FAILURE;
  }
  fwrite(response.buffer, 1, response.size, fp);
  fclose(fp);
  curl_easy_cleanup(curl);
  free(response.buffer);
  return EXIT_SUCCESS;
}