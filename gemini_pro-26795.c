//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: Ada Lovelace
#include <curl/curl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Declare a data structure to store the response data.
typedef struct {
  char *data;
  size_t size;
} ResponseData;

// Define a callback function to handle the response data.
static size_t write_callback(void *ptr, size_t size, size_t nmemb, void *userdata) {
  ResponseData *responseData = (ResponseData *)userdata;

  // Calculate the total size of the response data so far.
  size_t totalSize = responseData->size + (size * nmemb);

  // Reallocate the response data buffer to accommodate the new data.
  responseData->data = (char *)realloc(responseData->data, totalSize + 1);
  if (responseData->data == NULL) {
    return 0;
  }

  // Copy the new data into the response data buffer.
  memcpy(responseData->data + responseData->size, ptr, size * nmemb);

  // Update the size of the response data.
  responseData->size = totalSize;

  // Add a null-terminator to the end of the response data.
  responseData->data[responseData->size] = '\0';

  // Return the number of bytes processed.
  return size * nmemb;
}

// Define the main function.
int main(int argc, char **argv) {
  // Check if the required arguments are provided.
  if (argc != 3) {
    printf("Usage: %s <URL> <Output file>\n", argv[0]);
    return 1;
  }

  // Get the URL and the output file name from the command line arguments.
  char *url = argv[1];
  char *outputFileName = argv[2];

  // Initialize the libcurl library.
  curl_global_init(CURL_GLOBAL_DEFAULT);

  // Create a new curl session.
  CURL *curl = curl_easy_init();
  if (curl == NULL) {
    fprintf(stderr, "Failed to initialize curl.\n");
    return 1;
  }

  // Set the URL for the request.
  curl_easy_setopt(curl, CURLOPT_URL, url);

  // Set the callback function for the response data.
  curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);

  // Create a data structure to store the response data.
  ResponseData responseData = {NULL, 0};

  // Set the user data for the callback function.
  curl_easy_setopt(curl, CURLOPT_WRITEDATA, &responseData);

  // Send the HTTP request and get the response.
  CURLcode res = curl_easy_perform(curl);

  // Check if the HTTP request was successful.
  if (res != CURLE_OK) {
    fprintf(stderr, "Failed to send HTTP request: %s\n", curl_easy_strerror(res));
    curl_easy_cleanup(curl);
    curl_global_cleanup();
    return 1;
  }

  // Get the HTTP response code.
  long responseCode;
  curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &responseCode);

  // Check if the HTTP response code indicates success.
  if (responseCode != 200) {
    fprintf(stderr, "Received HTTP response code %ld, expected 200.\n", responseCode);
    curl_easy_cleanup(curl);
    curl_global_cleanup();
    return 1;
  }

  // Get the content type of the HTTP response.
  char *contentType;
  curl_easy_getinfo(curl, CURLINFO_CONTENT_TYPE, &contentType);

  // Print the response data to the console.
  printf("HTTP Response Data (%s):\n", contentType);
  printf("%s\n", responseData.data);

  // Open the output file.
  FILE *outputFile = fopen(outputFileName, "w");
  if (outputFile == NULL) {
    fprintf(stderr, "Failed to open output file: %s\n", outputFileName);
    curl_easy_cleanup(curl);
    curl_global_cleanup();
    return 1;
  }

  // Write the response data to the output file.
  fwrite(responseData.data, 1, responseData.size, outputFile);

  // Close the output file.
  fclose(outputFile);

  // Cleanup the curl session.
  curl_easy_cleanup(curl);

  // Cleanup the libcurl library.
  curl_global_cleanup();

  return 0;
}