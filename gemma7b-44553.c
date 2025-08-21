//Gemma-7B DATASET v1.0 Category: Website Uptime Monitor ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_URLS 10

typedef struct UrlStatus {
  char *url;
  int status_code;
  time_t last_checked;
} UrlStatus;

UrlStatus urls[MAX_URLS];

void update_url_status(char *url) {
  int i = 0;
  for (i = 0; i < MAX_URLS; i++) {
    if (urls[i].url == NULL) {
      urls[i].url = strdup(url);
      urls[i].status_code = 0;
      urls[i].last_checked = time(NULL);
      return;
    } else if (strcmp(urls[i].url, url) == 0) {
      urls[i].last_checked = time(NULL);
      return;
    }
  }

  // If no free slot, expand the array
  // (implementation omitted for brevity)
}

int main() {
  update_url_status("google.com");
  update_url_status("facebook.com");
  update_url_status("amazon.com");

  time_t now = time(NULL);
  int i = 0;
  for (i = 0; i < MAX_URLS; i++) {
    if (urls[i].url) {
      if (now - urls[i].last_checked >= 60) {
        printf("Checking status of %s...\n", urls[i].url);
        urls[i].status_code = rand() % 500; // Simulate status code
        printf("Status code: %d\n", urls[i].status_code);
        urls[i].last_checked = now;
      }
    }
  }

  return 0;
}