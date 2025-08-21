//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Our trusty URL sanitizer function, ready to vanquish malicious characters!
char *sanitize_url(const char *url) {
  char *sanitized_url = malloc(strlen(url) + 1);
  if (!sanitized_url) {
    fprintf(stderr, "Oh noes! Failed to allocate memory for the sanitized URL.\n");
    return NULL;
  }

  char c;
  int i = 0, j = 0;
  while ((c = url[i++])) {
    // Let's kick out the bad guys - angle brackets and ampersands have no place in our pure URL!
    if (c != '<' && c != '>' && c != '&') {
      sanitized_url[j++] = c;
    }
  }
  sanitized_url[j] = '\0'; // Don't forget to terminate the sanitized string properly!

  return sanitized_url;
}

int main() {
  // Initialize the magical CURL library!
  curl_global_init(CURL_GLOBAL_ALL);

  // Let's fetch a URL and give it a good scrubbing!
  CURL *curl = curl_easy_init();
  if (!curl) {
    fprintf(stderr, "Uh-oh! Failed to initialize CURL. Time to panic!\n");
    return EXIT_FAILURE;
  }

  char *url = "http://example.com/page?naughtyChars=<script>alert('Gotcha!')</script>";
  printf("Original URL: %s\n", url);

  // Send the URL to our sanitizer to work its magic!
  char *sanitized_url = sanitize_url(url);
  if (!sanitized_url) {
    fprintf(stderr, "Oops! Sanitization failed miserably.\n");
    curl_easy_cleanup(curl);
    return EXIT_FAILURE;
  }
  printf("Sanitized URL: %s\n", sanitized_url);

  // Now, let's actually fetch the sanitized URL using CURL!
  curl_easy_setopt(curl, CURLOPT_URL, sanitized_url);
  CURLcode res = curl_easy_perform(curl);
  if (res != CURLE_OK) {
    fprintf(stderr, "Uh-oh! CURL request failed with error code %d.\n", res);
    curl_easy_cleanup(curl);
    free(sanitized_url);
    return EXIT_FAILURE;
  }

  // Mission accomplished! We've retrieved the page without any malicious hijinks.
  printf("Success! We've downloaded the page without any nasty surprises.\n");

  // Tidy up after ourselves!
  curl_easy_cleanup(curl);
  free(sanitized_url);
  curl_global_cleanup();

  return EXIT_SUCCESS;
}