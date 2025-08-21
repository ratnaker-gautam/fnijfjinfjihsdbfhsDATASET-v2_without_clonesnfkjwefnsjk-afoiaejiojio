//GEMINI-pro DATASET v1.0 Category: Internet Speed Test Application ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>
#include <sys/time.h>

#define NUM_URLS 10
#define URL_LENGTH 128

bool is_connected() {
  FILE *fp;
  char buffer[256];
  int status;

  fp = popen("ping -c 1 google.com", "r");
  if (fp == NULL) {
    return false;
  }

  while (fgets(buffer, sizeof(buffer), fp) != NULL) {
    if (strstr(buffer, "100% packet loss") != NULL) {
      return false;
    }
  }

  status = pclose(fp);
  if (status != 0) {
    return false;
  }

  return true;
}

void test_urls(char **urls, int num_urls) {
  int i;
  struct timeval start, end;
  double elapsed_time;
  FILE *fp;
  char buffer[URL_LENGTH];

  for (i = 0; i < num_urls; i++) {
    gettimeofday(&start, NULL);
    fp = fopen(urls[i], "r");
    if (fp == NULL) {
      printf("Error opening URL: %s\n", urls[i]);
      continue;
    }

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
      /* Do something with the data from the URL */
    }

    fclose(fp);

    gettimeofday(&end, NULL);
    elapsed_time = (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec) / 1000000.0;
    printf("Elapsed time for URL %d: %f seconds\n", i, elapsed_time);
  }
}

int main() {
  char *urls[NUM_URLS] = {
    "http://www.google.com",
    "http://www.yahoo.com",
    "http://www.amazon.com",
    "http://www.facebook.com",
    "http://www.twitter.com",
    "http://www.wikipedia.org",
    "http://www.cnn.com",
    "http://www.espn.com",
    "http://www.bbc.com",
    "http://www.nytimes.com",
  };

  if (!is_connected()) {
    printf("Error: Not connected to the Internet\n");
    return 1;
  }

  test_urls(urls, NUM_URLS);

  return 0;
}