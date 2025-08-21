//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <time.h>

// User-defined struct to hold website information
typedef struct website {
  char *url;                // Website URL
  time_t last_checked;       // Last time the website was checked
  int status_code;          // HTTP status code of the last check
  char *status_message;     // HTTP status message of the last check
} website_t;

// Function to check the status of a website
int check_website(website_t *website) {
  CURL *curl;
  CURLcode res;

  // Initialize the CURL library
  curl = curl_easy_init();
  if (curl == NULL) {
    printf("Error initializing CURL\n");
    return -1;
  }

  // Set the URL to check
  curl_easy_setopt(curl, CURLOPT_URL, website->url);

  // Set a timeout for the request
  curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10);

  // Perform the request and store the result in a string
  char *response = NULL;
  curl_easy_perform(curl);
  curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &website->status_code);
  curl_easy_getinfo(curl, CURLINFO_EFFECTIVE_URL, &response);

  // Update the website's last checked time
  website->last_checked = time(NULL);

  // Cleanup the CURL library
  curl_easy_cleanup(curl);

  // Free the response string
  free(response);

  return 0;
}

// Function to print the status of a website
void print_website_status(website_t *website) {
  printf("URL: %s\n", website->url);
  printf("Last checked: %s", ctime(&website->last_checked));
  printf("Status code: %d\n", website->status_code);
  printf("Status message: %s\n", website->status_message);
}

// Function to monitor a website
void monitor_website(website_t *website) {
  // Check the website's status
  if (check_website(website) != 0) {
    printf("Error checking website\n");
    return;
  }

  // Print the website's status
  print_website_status(website);

  // Sleep for a minute before checking the website again
  sleep(60);

  // Monitor the website again
  monitor_website(website);
}

int main() {
  // Create a website object
  website_t website;

  // Set the website's URL
  website.url = "https://example.com";

  // Monitor the website
  monitor_website(&website);

  return 0;
}