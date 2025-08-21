//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <curl/curl.h>

// Check website uptime
int check_uptime(char *url) {
  CURL *curl;
  CURLcode res;
  long code;
  
  curl_global_init(CURL_GLOBAL_ALL);
  curl = curl_easy_init();
  if (curl) {
    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_NOBODY, 1L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10);

    res = curl_easy_perform(curl);
    if (res == CURLE_OK) {
      curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &code);
      if (code == 200) {
        return 1; // Website is up
      }
    }

    curl_easy_cleanup(curl);
    curl_global_cleanup();
  }

  return 0; // Website is down or inaccessible
}

int main() {
  char *urls[] = {"https://google.com", "https://example.com"};
  int num_urls = sizeof(urls) / sizeof(urls[0]);

  time_t start_time = time(NULL);
  printf("Starting website uptime monitoring at %s\n", ctime(&start_time));

  // Forever loop to monitor website uptime
  while (1) {
    for (int i = 0; i < num_urls; i++) {
      int uptime = check_uptime(urls[i]);
      const char *status = uptime ? "UP" : "DOWN";

      // Format and print the uptime status
      printf("%s: %s   %s\n", ctime(&start_time), urls[i], status);
    }

    // Sleep for 60 seconds before checking again
    sleep(60);
  }

  return 0;
}