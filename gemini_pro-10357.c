//GEMINI-pro DATASET v1.0 Category: Internet Speed Test Application ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <curl/curl.h>

#define URL "http://speedtest.googlefiber.net/speedtest/bytes.bin?size=10000000"
#define TIMEOUT 10

struct transfer_info {
  double start_time;
  double end_time;
  double size;
};

size_t write_callback(void *ptr, size_t size, size_t nmemb, void *data) {
  struct transfer_info *info = (struct transfer_info *)data;
  if (!info->start_time) {
    info->start_time = time(NULL);
  }
  info->end_time = time(NULL);
  info->size += size * nmemb;
  return size * nmemb;
}

int main() {
  CURL *curl;
  CURLcode res;
  struct transfer_info info = {0};
  char error_buffer[CURL_ERROR_SIZE] = {0};

  curl = curl_easy_init();
  if (!curl) {
    fprintf(stderr, "curl_easy_init() failed\n");
    return EXIT_FAILURE;
  }

  curl_easy_setopt(curl, CURLOPT_URL, URL);
  curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
  curl_easy_setopt(curl, CURLOPT_WRITEDATA, &info);
  curl_easy_setopt(curl, CURLOPT_ERRORBUFFER, error_buffer);
  curl_easy_setopt(curl, CURLOPT_TIMEOUT, TIMEOUT);

  res = curl_easy_perform(curl);
  if (res != CURLE_OK) {
    fprintf(stderr, "curl_easy_perform() failed: %s\n", error_buffer);
    curl_easy_cleanup(curl);
    return EXIT_FAILURE;
  }

  curl_easy_cleanup(curl);

  double elapsed_time = info.end_time - info.start_time;
  if (elapsed_time <= 0) {
    fprintf(stderr, "Elapsed time is invalid\n");
    return EXIT_FAILURE;
  }

  double speed = info.size / elapsed_time / 1024 / 1024;

  printf("Speed: %.2f MB/s\n", speed);

  return EXIT_SUCCESS;
}