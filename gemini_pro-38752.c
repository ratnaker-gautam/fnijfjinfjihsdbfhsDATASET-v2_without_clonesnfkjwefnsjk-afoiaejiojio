//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Function to check the uptime of a website
int check_uptime(char *url) {
  CURL *curl;
  CURLcode res;

  // Initialize the curl session
  curl = curl_easy_init();
  if (curl) {
    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_NOBODY, 1L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);
    curl_easy_setopt(curl, CURLOPT_HEADER, 1L);

    res = curl_easy_perform(curl);

    // Check the response code
    if (res == CURLE_OK) {
      long response_code;
      curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);

      // Return 1 if the response code is 200
      if (response_code == 200L) {
        return 1;
      }
    }

    // Cleanup the curl session
    curl_easy_cleanup(curl);
  }

  // Return 0 if the website is down or cannot be reached
  return 0;
}

// Main function
int main(int argc, char *argv[]) {
  // Check the number of arguments
  if (argc < 2) {
    printf("Usage: %s <website URL>\n", argv[0]);
    return 1;
  }

  // Check the uptime of the website
  int uptime = check_uptime(argv[1]);

  // Print the result
  if (uptime) {
    printf("Website is up\n");
  } else {
    printf("Website is down\n");
  }

  return 0;
}