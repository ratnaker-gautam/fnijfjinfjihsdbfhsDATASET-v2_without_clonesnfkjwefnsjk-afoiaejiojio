//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: mind-bending
// Prepare to venture into a realm of HTTP mastery.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Let us craft a mystical URL, where data shall be summoned.
#define URL "https://api.example.com/endpoint"

// A sacred tome to hold the server's response, its secrets yet to be unveiled.
typedef struct ResponseData {
  char *data;
  long size;
} ResponseData;

// A mystical function to gather the server's wisdom.
size_t collect_wisdom(void *ptr, size_t size, size_t nmemb, ResponseData *data) {
  // Expand the tome to accommodate the new knowledge.
  data->data = realloc(data->data, data->size + (size * nmemb) + 1);
  if (!data->data) return 0;

  // Inscribe the wisdom upon the tome.
  memcpy(data->data + data->size, ptr, size * nmemb);
  data->size += size * nmemb;

  // Mark the end of the tome with a sacred incantation.
  data->data[data->size] = '\0';

  // Speak the size of the wisdom.
  return size * nmemb;
}

int main() {
  // Summon the oracle, a conduit to the server's wisdom.
  CURL *oracle = curl_easy_init();

  if (!oracle) {
    // Alas, the oracle could not be summoned.
    fprintf(stderr, "Unable to summon the oracle.\n");
    return EXIT_FAILURE;
  }

  // Prepare the oracle for the sacred pilgrimage to the URL.
  curl_easy_setopt(oracle, CURLOPT_URL, URL);
  curl_easy_setopt(oracle, CURLOPT_FOLLOWLOCATION, 1);

  // Create a tome to hold the server's response.
  ResponseData response = {NULL, 0};

  // Bind the oracle to the tome, that it may inscribe its wisdom.
  curl_easy_setopt(oracle, CURLOPT_WRITEFUNCTION, collect_wisdom);
  curl_easy_setopt(oracle, CURLOPT_WRITEDATA, &response);

  // Perform the pilgrimage, seeking the server's enlightenment.
  CURLcode pilgrimage = curl_easy_perform(oracle);

  if (pilgrimage != CURLE_OK) {
    // The pilgrimage failed, the oracle could not reach the server.
    fprintf(stderr, "Pilgrimage failed: %s\n", curl_easy_strerror(pilgrimage));
    curl_easy_cleanup(oracle);
    free(response.data);
    return EXIT_FAILURE;
  }

  // The pilgrimage was a success, the oracle has returned with wisdom.
  long http_code;
  curl_easy_getinfo(oracle, CURLINFO_RESPONSE_CODE, &http_code);

  if (http_code != 200) {
    // The server responded with a non-200 status code.
    fprintf(stderr, "Pilgrimage failed with HTTP code: %ld\n", http_code);
    curl_easy_cleanup(oracle);
    free(response.data);
    return EXIT_FAILURE;
  }

  // The oracle has spoken, its wisdom lies in the tome.
  printf("Server response: %s\n", response.data);

  // Free the tome, releasing the wisdom into the ether.
  free(response.data);

  // Release the oracle, its duty now fulfilled.
  curl_easy_cleanup(oracle);

  return EXIT_SUCCESS;
}