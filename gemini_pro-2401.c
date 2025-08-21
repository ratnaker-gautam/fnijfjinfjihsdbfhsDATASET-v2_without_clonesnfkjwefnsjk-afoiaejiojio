//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
  CURL *curl;
  char *url;
  char buf[BUF_SIZE];
  size_t len;
  int i;

  if (argc < 2) {
    fprintf(stderr, "Usage: %s <url>\n", argv[0]);
    return EXIT_FAILURE;
  }

  url = argv[1];

  curl = curl_easy_init();
  if (!curl) {
    fprintf(stderr, "curl_easy_init() failed\n");
    return EXIT_FAILURE;
  }

  curl_easy_setopt(curl, CURLOPT_URL, url);
  curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, fwrite);
  curl_easy_setopt(curl, CURLOPT_WRITEDATA, stdout);

  len = curl_easy_perform(curl);
  if (len != CURLE_OK) {
    fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(len));
    return EXIT_FAILURE;
  }

  curl_easy_cleanup(curl);

  for (i = 0; i < len; i++) {
    if (buf[i] == '<') {
      buf[i] = '&';
    } else if (buf[i] == '>') {
      buf[i] = ';';
    }
  }

  fwrite(buf, len, 1, stdout);

  return EXIT_SUCCESS;
}