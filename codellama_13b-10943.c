//Code Llama-13B DATASET v1.0 Category: Website Uptime Monitor ; Style: satisfied
/*
* Website Uptime Monitor
*
* Author: [Your Name]
* Date: [Today's Date]
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <curl/curl.h>

#define MAX_URL_LEN 256
#define MAX_ERR_LEN 256
#define MAX_TIME_LEN 64

int main(int argc, char *argv[]) {
  // Check command-line arguments
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <website_url>\n", argv[0]);
    return 1;
  }

  // Initialize curl
  CURL *curl = curl_easy_init();
  if (!curl) {
    fprintf(stderr, "Failed to initialize curl\n");
    return 1;
  }

  // Set curl options
  curl_easy_setopt(curl, CURLOPT_URL, argv[1]);
  curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
  curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, NULL);
  curl_easy_setopt(curl, CURLOPT_WRITEDATA, NULL);

  // Create a time struct to store current time
  time_t rawtime;
  struct tm *timeinfo;
  char current_time[MAX_TIME_LEN];

  // Loop until user presses Ctrl+C
  while (1) {
    // Get current time
    time(&rawtime);
    timeinfo = localtime(&rawtime);
    strftime(current_time, MAX_TIME_LEN, "%Y-%m-%d %H:%M:%S", timeinfo);

    // Perform the request
    CURLcode res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
      fprintf(stderr, "Failed to perform request: %s\n", curl_easy_strerror(res));
      return 1;
    }

    // Get the response code
    long response_code;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);

    // Print the response code and time
    printf("%s - Response code: %ld\n", current_time, response_code);

    // Wait for 1 second before making another request
    sleep(1);
  }

  // Clean up curl
  curl_easy_cleanup(curl);

  return 0;
}