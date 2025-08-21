//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: introspective
// Skeletons in the Network Closet: A C Website Uptime Monitor

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Our trusty sentinel, guarding the gates of the internet
typedef struct url_sentinel {
  char *url;          // The URL we're keeping a watchful eye on
  int last_status;    // The last status code we received
  time_t last_check;  // The timestamp of our last check
} url_sentinel;

// Our watchful gaze upon the digital horizon
void check_url(url_sentinel *sentinel) {
  CURL *curl = curl_easy_init();
  if (!curl) {
    fprintf(stderr, "Failed to initialize cURL\n");
    exit(EXIT_FAILURE);
  }

  // Prepare our request
  curl_easy_setopt(curl, CURLOPT_URL, sentinel->url);
  curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, NULL);
  curl_easy_setopt(curl, CURLOPT_TIMEOUT, 5); // Give it a quick glance
  curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1); // Chase those pesky redirects

  // Time to peek behind the curtain
  CURLcode result = curl_easy_perform(curl);

  // Analyze the response
  long status_code;
  curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &status_code);
  sentinel->last_status = (int)status_code;
  sentinel->last_check = time(NULL);

  curl_easy_cleanup(curl);
}

// An eternal vigil, forever scanning the shadows
int main(void) {
  // Initialize our sentinels
  url_sentinel sentinel1 = {"https://www.example1.com", -1, 0};
  url_sentinel sentinel2 = {"https://www.example2.com", -1, 0};

  // An endless loop, a tribute to the ceaseless nature of the internet
  while (1) {
    // Check on our sentinels
    check_url(&sentinel1);
    check_url(&sentinel2);

    // A brief pause before our next sweep
    sleep(30);

    // A quick peek at our findings
    printf("Sentinel 1: URL: %s, Last Status: %d, Last Check: %ld\n",
           sentinel1.url, sentinel1.last_status, sentinel1.last_check);
    printf("Sentinel 2: URL: %s, Last Status: %d, Last Check: %ld\n",
           sentinel2.url, sentinel2.last_status, sentinel2.last_check);

    // A moment of reflection
    if (sentinel1.last_status != 200 || sentinel2.last_status != 200) {
      printf("Warning: One or more URLs are down!\n");
    } else {
      printf("All is well in the digital realm.\n");
    }
  }

  return EXIT_SUCCESS;
}