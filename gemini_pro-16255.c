//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Callback function to process URL data
size_t write_data(void *ptr, size_t size, size_t nmemb, void *stream) {
  char *data = (char *)ptr;
  size_t total_size = size * nmemb;

  // Check for valid data
  if (total_size < 1) {
    return 0;
  }

  // Allocate memory to store the sanitized URL
  char *sanitized_url = malloc(total_size + 1);
  if (sanitized_url == NULL) {
    return 0;
  }

  // Copy the URL data into the sanitized buffer
  memcpy(sanitized_url, data, total_size);
  sanitized_url[total_size] = '\0';

  // Replace unsafe characters with escaped sequences
  for (size_t i = 0; i < total_size; i++) {
    switch (sanitized_url[i]) {
    case '<':
      sanitized_url[i] = '%3C';
      break;
    case '>':
      sanitized_url[i] = '%3E';
      break;
    case '#':
      sanitized_url[i] = '%23';
      break;
    case '%':
      sanitized_url[i] = '%25';
      break;
    case '{':
      sanitized_url[i] = '%7B';
      break;
    case '}':
      sanitized_url[i] = '%7D';
      break;
    case '|':
      sanitized_url[i] = '%7C';
      break;
    case '\\':
      sanitized_url[i] = '%5C';
      break;
    case '^':
      sanitized_url[i] = '%5E';
      break;
    case '`':
      sanitized_url[i] = '%60';
      break;
    }
  }

  // Write the sanitized URL to the stream
  fwrite(sanitized_url, 1, total_size, (FILE *)stream);

  // Free the allocated memory
  free(sanitized_url);

  // Return the total number of bytes processed
  return total_size;
}

// Main function to sanitize a URL
int main(int argc, char **argv) {
  // Check for valid arguments
  if (argc < 2) {
    printf("Usage: %s <URL>\n", argv[0]);
    return 1;
  }

  // Initialize the CURL library
  curl_global_init(CURL_GLOBAL_DEFAULT);

  // Create a new CURL handle
  CURL *curl = curl_easy_init();
  if (curl == NULL) {
    printf("Error: Failed to initialize CURL\n");
    return 1;
  }

  // Set the URL to be sanitized
  curl_easy_setopt(curl, CURLOPT_URL, argv[1]);

  // Set the write callback function
  curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);

  // Set the stream to write the sanitized URL to
  curl_easy_setopt(curl, CURLOPT_WRITEDATA, stdout);

  // Perform the HTTP request
  CURLcode result = curl_easy_perform(curl);
  if (result != CURLE_OK) {
    printf("Error: Failed to sanitize URL [%s]\n", curl_easy_strerror(result));
    return 1;
  }

  // Cleanup the CURL handle
  curl_easy_cleanup(curl);

  // Deinitialize the CURL library
  curl_global_cleanup();

  return 0;
}