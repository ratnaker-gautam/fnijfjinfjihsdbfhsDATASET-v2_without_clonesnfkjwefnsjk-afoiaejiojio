//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <curl/curl.h>

int main(int argc, char *argv[])
{
  CURL *curl;
  CURLcode res;

  char *url;
  char *response;

  if (argc < 2) {
    printf("Usage: %s <URL>\n", argv[0]);
    return 1;
  }

  url = argv[1];

  curl = curl_easy_init();
  if (!curl) {
    fprintf(stderr, "curl_easy_init failed\n");
    return 2;
  }

  curl_easy_setopt(curl, CURLOPT_URL, url);

  /* Perform the request, res will get the return code */
  res = curl_easy_perform(curl);

  /* Check for errors */
  if (res != CURLE_OK) {
    fprintf(stderr, "curl_easy_perform() failed: %s\n",
            curl_easy_strerror(res));
    curl_easy_cleanup(curl);
    return 3;
  }

  /* Get the response */
  res = curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response);
  if (res != CURLE_OK) {
    fprintf(stderr, "curl_easy_getinfo() failed: %s\n",
            curl_easy_strerror(res));
    curl_easy_cleanup(curl);
    return 4;
  }

  printf("Response code: %s\n", response);

  /* Cleanup */
  curl_easy_cleanup(curl);

  return 0;
}