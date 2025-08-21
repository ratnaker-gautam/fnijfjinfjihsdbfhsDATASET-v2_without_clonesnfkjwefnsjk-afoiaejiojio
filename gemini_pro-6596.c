//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <curl/curl.h>

// Custom data structure to hold website information
typedef struct website {
  char *url;
  int status_code;
  time_t last_checked;
} website_t;

// Function to check the status of a website
int check_website(website_t *website) {
  CURL *curl;
  CURLcode res;

  // Initialize the CURL library
  curl = curl_easy_init();
  if (!curl) {
    fprintf(stderr, "Failed to initialize CURL!\n");
    return -1;
  }

  // Set the URL to retrieve
  curl_easy_setopt(curl, CURLOPT_URL, website->url);

  // Follow redirects (to handle 301 and 302 redirects)
  curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);

  // Set the timeout for the request
  curl_easy_setopt(curl, CURLOPT_TIMEOUT, 5L);

  // Send the request and get the response
  res = curl_easy_perform(curl);

  // Get the HTTP status code
  curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &website->status_code);

  // Update the last checked time
  website->last_checked = time(NULL);

  // Cleanup the CURL library
  curl_easy_cleanup(curl);

  // Return the status code
  return website->status_code;
}

// Function to print the website information
void print_website_info(website_t *website) {
  printf("Website: %s\n", website->url);
  printf("Status Code: %d\n", website->status_code);
  printf("Last Checked: %s\n", ctime(&website->last_checked));
}

// Main function
int main(int argc, char **argv) {
  // Create a list of websites to monitor
  website_t websites[] = {
    { .url = "https://google.com" },
    { .url = "https://facebook.com" },
    { .url = "https://twitter.com" },
    { .url = "https://amazon.com" },
    { .url = "https://microsoft.com" },
  };

  // Check the status of each website
  for (int i = 0; i < sizeof(websites) / sizeof(website_t); i++) {
    website_t *website = &websites[i];
    int status_code = check_website(website);
    if (status_code == 200) {
      printf("Website %s is up and running!\n", website->url);
    } else {
      printf("Website %s is down or unreachable (Status Code: %d)\n", website->url, status_code);
    }
  }

  // Print the website information for debugging purposes
  for (int i = 0; i < sizeof(websites) / sizeof(website_t); i++) {
    website_t *website = &websites[i];
    print_website_info(website);
  }

  // Exit the program
  return 0;
}