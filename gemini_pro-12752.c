//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <curl/curl.h>

#define MAX_URLS 100
#define MAX_URL_LEN 256
#define MIN_DELAY 60
#define MAX_DELAY 3600

// Structure to store URL and its last checked time
typedef struct {
  char url[MAX_URL_LEN];
  time_t last_checked;
} url_info;

// Global variables
url_info urls[MAX_URLS];
int num_urls = 0;
int delay = MIN_DELAY;

// Function to add a URL to the monitor
void add_url(char *url) {
  if (num_urls < MAX_URLS) {
    strcpy(urls[num_urls].url, url);
    urls[num_urls].last_checked = 0;
    num_urls++;
  } else {
    fprintf(stderr, "Maximum number of URLs reached (%d).", MAX_URLS);
  }
}

// Function to check if a URL is up
int is_up(char *url) {
  CURL *curl;
  CURLcode res;

  curl = curl_easy_init();
  if (!curl) {
    fprintf(stderr, "curl_easy_init() failed!");
    return 0;
  }

  curl_easy_setopt(curl, CURLOPT_URL, url);
  curl_easy_setopt(curl, CURLOPT_NOBODY, 1);
  curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10);

  res = curl_easy_perform(curl);
  curl_easy_cleanup(curl);

  if (res == CURLE_OK) {
    return 1;
  } else {
    return 0;
  }
}

// Function to check all URLs in the monitor
void check_urls() {
  int i;

  for (i = 0; i < num_urls; i++) {
    if (time(NULL) - urls[i].last_checked >= delay) {
      if (is_up(urls[i].url)) {
        printf("The website %s is up!\n", urls[i].url);
      } else {
        printf("The website %s is down!\n", urls[i].url);
      }
      urls[i].last_checked = time(NULL);
    }
  }
}

// Function to print the help message
void print_help() {
  printf("Usage: sherlock-uptime-monitor [options] <urls>\n");
  printf("Options:\n");
  printf("  -d <delay>  Set the delay between checks (default: %d seconds)\n", MIN_DELAY);
  printf("  -h          Print this help message\n");
  printf("Examples:\n");
  printf("  sherlock-uptime-monitor www.google.com www.amazon.com\n");
  printf("  sherlock-uptime-monitor -d 300 www.example.com\n");
}

// Main function
int main(int argc, char *argv[]) {
  int opt;

  // Parse command-line arguments
  while ((opt = getopt(argc, argv, "d:h")) != -1) {
    switch (opt) {
      case 'd':
        delay = atoi(optarg);
        if (delay < MIN_DELAY || delay > MAX_DELAY) {
          fprintf(stderr, "Delay must be between %d and %d seconds.", MIN_DELAY, MAX_DELAY);
          return 1;
        }
        break;
      case 'h':
        print_help();
        return 0;
      default:
        fprintf(stderr, "Unknown option: %c", opt);
        return 1;
    }
  }

  // Add URLs to the monitor
  for (int i = optind; i < argc; i++) {
    add_url(argv[i]);
  }

  if (num_urls == 0) {
    fprintf(stderr, "No URLs provided.");
    return 1;
  }

  // Print initial status of URLs
  printf("Initial status of websites:\n");
  check_urls();

  // Main loop
  while (1) {
    sleep(delay);
    check_urls();
  }

  return 0;
}