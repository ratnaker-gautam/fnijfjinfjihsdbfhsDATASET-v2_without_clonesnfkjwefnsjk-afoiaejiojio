//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

int main(int argc, char *argv[]) {
  CURL *curl;
  CURLcode res;
  char *buffer;
  long len;

  /* Initialize cURL */
  curl = curl_easy_init();
  if (!curl) {
    fprintf(stderr, "curl_easy_init() failed\n");
    return EXIT_FAILURE;
  }

  /* Set the URL to fetch */
  curl_easy_setopt(curl, CURLOPT_URL, argv[1]);

  /* Set the buffer to store the response */
  buffer = malloc(1024);
  if (!buffer) {
    fprintf(stderr, "malloc() failed\n");
    curl_easy_cleanup(curl);
    return EXIT_FAILURE;
  }
  curl_easy_setopt(curl, CURLOPT_WRITEDATA, buffer);

  /* Perform the request */
  res = curl_easy_perform(curl);
  if (res != CURLE_OK) {
    fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
    curl_easy_cleanup(curl);
    free(buffer);
    return EXIT_FAILURE;
  }

  /* Get the length of the response */
  len = (long)curl_easy_getinfo(curl, CURLINFO_CONTENT_LENGTH_DOWNLOAD, NULL);

  /* Print the response */
  printf("%s\n", buffer);

  /* Cleanup cURL */
  curl_easy_cleanup(curl);
  free(buffer);

  return EXIT_SUCCESS;
}