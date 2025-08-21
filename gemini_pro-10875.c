//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: asynchronous
#include <curl/curl.h>
#include <stdio.h>
#include <stdlib.h>

static size_t write_callback(char *ptr, size_t size, size_t nmemb, void *userdata)
{
  (void)userdata;
  fwrite(ptr, size, nmemb, stdout);
  return size * nmemb;
}

static void curl_init(CURL *curl)
{
  curl_easy_setopt(curl, CURLOPT_URL, "https://example.com");
  curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
  curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
  curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);
  curl_easy_setopt(curl, CURLOPT_USERAGENT, "My Cool User Agent");
}

int main(void)
{
  CURL *curl;
  CURLM *multi_handle;
  int running;

  curl = curl_easy_init();
  if (!curl) {
    fprintf(stderr, "curl_easy_init() failed\n");
    return EXIT_FAILURE;
  }

  curl_init(curl);

  multi_handle = curl_multi_init();
  if (!multi_handle) {
    fprintf(stderr, "curl_multi_init() failed\n");
    curl_easy_cleanup(curl);
    return EXIT_FAILURE;
  }

  curl_multi_add_handle(multi_handle, curl);

  do {
    int still_running;
    curl_multi_perform(multi_handle, &still_running);
    running = still_running;
  } while (running);

  curl_multi_remove_handle(multi_handle, curl);
  curl_easy_cleanup(curl);
  curl_multi_cleanup(multi_handle);

  return EXIT_SUCCESS;
}