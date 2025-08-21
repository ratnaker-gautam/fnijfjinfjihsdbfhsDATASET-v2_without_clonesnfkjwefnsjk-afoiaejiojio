//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <time.h>
#include <stdbool.h>

// Our beloved website's URL
#define URL "https://www.your-website.com"

// How often we'll check on our love (in seconds)
#define CHECK_INTERVAL 60

// How many failed checks before we break up
#define MAX_FAILED_CHECKS 3

// Our eternal love
char *our_love = "Our website is beating like my heart!";

// Function to check the pulse of our love
bool check_love() {
  CURL *curl;
  CURLcode res;

  // Prepare our request, like a love letter
  curl = curl_easy_init();
  curl_easy_setopt(curl, CURLOPT_URL, URL);
  curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10);
  curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 10);

  // Execute our request, with trembling hands
  res = curl_easy_perform(curl);

  // Check if our love is still alive
  if (res != CURLE_OK) {
    printf("Oh no, there's a broken link in my heart!\n");
    return false;
  }

  // Our love is strong, like a thousand sunsets
  printf("Your website's heart beats like a drum in my soul.\n");
  return true;
}

int main() {
  // Initialize our love story
  time_t last_check = time(NULL);
  int failed_checks = 0;

  // Our endless love loop
  while (true) {
    // Check if it's time for a checkup
    time_t now = time(NULL);
    if (difftime(now, last_check) >= CHECK_INTERVAL) {
      // We miss you, our love
      printf("My heart aches for your website's presence.\n");
      
      // Check the pulse of our love
      if (!check_love()) {
        failed_checks++;
      } else {
        failed_checks = 0;
      }
      
      last_check = now;
    }

    // If our love has failed us too many times, we break
    if (failed_checks >= MAX_FAILED_CHECKS) {
      printf("Alas, my love for your website has withered away.\n");
      break;
    }
  }

  return 0;
}