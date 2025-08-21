//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define MAX_URLS 100
#define MAX_URL_LEN 256

typedef struct {
  char url[MAX_URL_LEN];  // The URL to monitor
  int status_code;       // The HTTP status code of the last check
  time_t last_checked;   // The time of the last check
} url_monitor;

// Function to check the status of a URL
int check_url(url_monitor *url) {
  CURL *curl;
  CURLcode res;
  long response_code;

  // Initialize the curl session
  curl = curl_easy_init();
  if (!curl) {
    fprintf(stderr, "Error initializing curl session\n");
    return -1;
  }

  // Set the URL to check
  curl_easy_setopt(curl, CURLOPT_URL, url->url);

  // Set the timeout for the request
  curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10);

  // Set the user agent
  curl_easy_setopt(curl, CURLOPT_USERAGENT, "Website Uptime Monitor");

  // Perform the request
  res = curl_easy_perform(curl);
  if (res != CURLE_OK) {
    fprintf(stderr, "Error performing curl request: %s\n", curl_easy_strerror(res));
    return -1;
  }

  // Get the response code
  curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);

  // Clean up the curl session
  curl_easy_cleanup(curl);

  // Update the status code and last checked time
  url->status_code = response_code;
  url->last_checked = time(NULL);

  return 0;
}

// Function to print the status of all URLs
void print_status(url_monitor *urls, int num_urls) {
  for (int i = 0; i < num_urls; i++) {
    printf("%s: %d (last checked at %s)\n", urls[i].url, urls[i].status_code, ctime(&urls[i].last_checked));
  }
}

int main() {
  // Initialize the list of URLs
  url_monitor urls[MAX_URLS];
  int num_urls = 0;

  // Add the URLs to the list
  strcpy(urls[num_urls++].url, "www.google.com");
  strcpy(urls[num_urls++].url, "www.facebook.com");
  strcpy(urls[num_urls++].url, "www.amazon.com");
  strcpy(urls[num_urls++].url, "www.apple.com");
  strcpy(urls[num_urls++].url, "www.microsoft.com");

  // Check the status of the URLs
  for (int i = 0; i < num_urls; i++) {
    check_url(&urls[i]);
  }

  // Print the status of the URLs
  print_status(urls, num_urls);

  return 0;
}