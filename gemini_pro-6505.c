//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: lively
#include <curl/curl.h>
#include <stdio.h>
#include <stdlib.h>

// Our custom write callback function that will be called by libcurl
// for every bit of data received.
size_t write_callback(void *ptr, size_t size, size_t nmemb, void *stream) {
  // Cast the stream argument back to our FILE pointer.
  FILE *fp = (FILE *)stream;

  // Write the data to the file.
  size_t written = fwrite(ptr, size, nmemb, fp);

  // Return the number of bytes written.
  return written;
}

int main(int argc, char **argv) {
  // Initialize the libcurl library.
  curl_global_init(CURL_GLOBAL_ALL);

  // Create a new curl handle.
  CURL *curl = curl_easy_init();

  // Set the URL to fetch.
  curl_easy_setopt(curl, CURLOPT_URL, "http://example.com");

  // Set the write callback function to use.
  curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);

  // Open a file to save the response to.
  FILE *fp = fopen("response.html", "wb");

  // Set the stream to use for writing the response.
  curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);

  // Perform the HTTP request.
  CURLcode res = curl_easy_perform(curl);

  // Close the file.
  fclose(fp);

  // Check for errors.
  if (res != CURLE_OK) {
    fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
    return EXIT_FAILURE;
  }

  // Clean up the curl handle.
  curl_easy_cleanup(curl);

  // Clean up the libcurl library.
  curl_global_cleanup();

  return EXIT_SUCCESS;
}