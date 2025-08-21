//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: Cryptic
#include <curl/curl.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define MAX_URL_LEN 2048

char *sanitize_url(char *url) {
  char *sanitized_url = malloc(MAX_URL_LEN);
  if (!sanitized_url) {
    return NULL;
  }

  CURLU *url_handle = curl_url();
  if (!url_handle) {
    free(sanitized_url);
    return NULL;
  }

  CURLUcode rc = curl_url_set(url_handle, CURLUPART_URL, url, 0);
  if (rc != CURLE_OK) {
    curl_url_cleanup(url_handle);
    free(sanitized_url);
    return NULL;
  }

  char *scheme = NULL;
  rc = curl_url_get(url_handle, CURLUPART_SCHEME, &scheme, 0);
  if (rc != CURLE_OK || !scheme || strcmp(scheme, "http") != 0 && strcmp(scheme, "https") != 0) {
    curl_url_cleanup(url_handle);
    free(sanitized_url);
    return NULL;
  }

  char *host = NULL;
  rc = curl_url_get(url_handle, CURLUPART_HOST, &host, 0);
  if (rc != CURLE_OK || !host) {
    curl_url_cleanup(url_handle);
    free(sanitized_url);
    return NULL;
  }

  char *path = NULL;
  rc = curl_url_get(url_handle, CURLUPART_PATH, &path, 0);
  if (rc != CURLE_OK || !path) {
    curl_url_cleanup(url_handle);
    free(sanitized_url);
    return NULL;
  }

  char *query = NULL;
  rc = curl_url_get(url_handle, CURLUPART_QUERY, &query, 0);
  if (rc != CURLE_OK || !query) {
    curl_url_cleanup(url_handle);
    free(sanitized_url);
    return NULL;
  }

  char *fragment = NULL;
  rc = curl_url_get(url_handle, CURLUPART_FRAGMENT, &fragment, 0);
  if (rc != CURLE_OK || !fragment) {
    curl_url_cleanup(url_handle);
    free(sanitized_url);
    return NULL;
  }

  snprintf(sanitized_url, MAX_URL_LEN, "%s://%s%s%s%s", scheme, host, path, query ? "?" : "", query);
  curl_url_cleanup(url_handle);
  free(scheme);
  free(host);
  free(path);
  free(query);
  free(fragment);
  return sanitized_url;
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    fprintf(stderr, "Usage: %s URL\n", argv[0]);
    return EXIT_FAILURE;
  }

  char *sanitized_url = sanitize_url(argv[1]);
  if (!sanitized_url) {
    fprintf(stderr, "Error sanitizing URL\n");
    return EXIT_FAILURE;
  }

  printf("Sanitized URL: %s\n", sanitized_url);
  free(sanitized_url);
  return EXIT_SUCCESS;
}