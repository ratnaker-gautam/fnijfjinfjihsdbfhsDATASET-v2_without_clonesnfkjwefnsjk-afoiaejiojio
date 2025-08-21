//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: future-proof
#include <curl/curl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define URL "https://example.com"

struct response_data {
  char *data;
  size_t size;
};

size_t write_callback(void *contents, size_t size, size_t nmemb, void *userp) {
  struct response_data *data = (struct response_data *)userp;
  size_t realsize = size * nmemb;

  data->data = realloc(data->data, data->size + realsize + 1);
  if (data->data == NULL) {
    /* out of memory! */
    printf("Error: out of memory\n");
    return 0;
  }

  memcpy(data->data + data->size, contents, realsize);
  data->size += realsize;
  data->data[data->size] = 0;

  return realsize;
}

int main(void) {
  CURL *curl;
  CURLcode res;
  struct response_data data = {NULL, 0};

  curl = curl_easy_init();
  if (curl) {
    curl_easy_setopt(curl, CURLOPT_URL, URL);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &data);
    res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
      fprintf(stderr, "Error: %s\n", curl_easy_strerror(res));
    } else {
      printf("%s", data.data);
    }
    free(data.data);
    curl_easy_cleanup(curl);
  }

  return 0;
}