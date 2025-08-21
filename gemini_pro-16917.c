//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: shocked
#include <curl/curl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Oh my god! This is insane!
static char *sanitize_url(const char *url) {
  if (!url) return NULL;

  CURLU *h = curl_url();
  if (!h) return NULL;

  // Sanitize the protocol
  char *protocol = NULL;
  CURLUcode res = curl_url_get(h, CURLUPART_SCHEME, &protocol, CURLU_NO_DEFAULT_PORT);
  if (res != CURLE_OK) {
    curl_url_cleanup(h);
    return NULL;
  }
  if (!protocol || strcmp(protocol, "https") != 0 && strcmp(protocol, "http") != 0) {
    curl_free(protocol);
    curl_url_cleanup(h);
    return NULL;
  }
  curl_free(protocol);

  // Sanitize the host
  char *host = NULL;
  res = curl_url_get(h, CURLUPART_HOST, &host, CURLU_NO_DEFAULT_PORT);
  if (res != CURLE_OK) {
    curl_url_cleanup(h);
    return NULL;
  }
  if (!host) {
    curl_url_cleanup(h);
    return NULL;
  }
  size_t len = strlen(host);
  for (size_t i = 0; i < len; i++) {
    if (!isalnum(host[i]) && host[i] != '.' && host[i] != '-') {
      curl_free(host);
      curl_url_cleanup(h);
      return NULL;
    }
  }
  if (len == 0) {
    curl_free(host);
    curl_url_cleanup(h);
    return NULL;
  }

  // Sanitize the port
  long port = 0;
  res = curl_url_get(h, CURLUPART_PORT, &port, CURLU_NO_DEFAULT_PORT);
  if (res == CURLE_OK) {
    if (port < 0 || port > 65535) {
      curl_url_cleanup(h);
      return NULL;
    }
  }

  // Sanitize the path
  char *path = NULL;
  res = curl_url_get(h, CURLUPART_PATH, &path, CURLU_NO_DEFAULT_PORT);
  if (res != CURLE_OK) {
    curl_url_cleanup(h);
    return NULL;
  }
  if (path) {
    len = strlen(path);
    for (size_t i = 0; i < len; i++) {
      if (!isalnum(path[i]) && path[i] != '/' && path[i] != '.' && path[i] != '-' && path[i] != '_' && path[i] != '~') {
        curl_free(path);
        curl_url_cleanup(h);
        return NULL;
      }
    }
    if (len == 0) {
      curl_free(path);
      path = NULL;
    }
  }

  // Sanitize the query
  char *query = NULL;
  res = curl_url_get(h, CURLUPART_QUERY, &query, CURLU_NO_DEFAULT_PORT);
  if (res == CURLE_OK) {
    if (query) {
      len = strlen(query);
      for (size_t i = 0; i < len; i++) {
        if (!isalnum(query[i]) && query[i] != '&' && query[i] != '=' && query[i] != '/' && query[i] != '.' && query[i] != '-' && query[i] != '_' && query[i] != '~') {
          curl_free(query);
          curl_url_cleanup(h);
          return NULL;
        }
      }
      if (len == 0) {
        curl_free(query);
        query = NULL;
      }
    }
  }

  // Sanitize the fragment
  char *fragment = NULL;
  res = curl_url_get(h, CURLUPART_FRAGMENT, &fragment, CURLU_NO_DEFAULT_PORT);
  if (res == CURLE_OK) {
    if (fragment) {
      len = strlen(fragment);
      for (size_t i = 0; i < len; i++) {
        if (!isalnum(fragment[i]) && fragment[i] != '&' && fragment[i] != '=' && fragment[i] != '/' && fragment[i] != '.' && fragment[i] != '-' && fragment[i] != '_' && fragment[i] != '~') {
          curl_free(fragment);
          curl_url_cleanup(h);
          return NULL;
        }
      }
      if (len == 0) {
        curl_free(fragment);
        fragment = NULL;
      }
    }
  }

  // Construct the sanitized URL
  char *sanitized_url = NULL;
  if (port != 0) {
    if (asprintf(&sanitized_url, "%s://%s:%ld%s%s%s", protocol, host, port, path ? path : "", query ? "?" : "", query ? query : "") < 0) {
      curl_free(host);
      curl_free(path);
      curl_free(query);
      curl_free(fragment);
      curl_url_cleanup(h);
      return NULL;
    }
  } else {
    if (asprintf(&sanitized_url, "%s://%s%s%s%s", protocol, host, path ? path : "", query ? "?" : "", query ? query : "") < 0) {
      curl_free(host);
      curl_free(path);
      curl_free(query);
      curl_free(fragment);
      curl_url_cleanup(h);
      return NULL;
    }
  }

  // Cleanup
  curl_free(host);
  curl_free(path);
  curl_free(query);
  curl_free(fragment);
  curl_url_cleanup(h);

  return sanitized_url;
}

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <URL>\n", argv[0]);
    return EXIT_FAILURE;
  }

  char *sanitized_url = sanitize_url(argv[1]);
  if (!sanitized_url) {
    fprintf(stderr, "Error: Failed to sanitize URL\n");
    return EXIT_FAILURE;
  }

  printf("Sanitized URL: %s\n", sanitized_url);
  free(sanitized_url);

  return EXIT_SUCCESS;
}