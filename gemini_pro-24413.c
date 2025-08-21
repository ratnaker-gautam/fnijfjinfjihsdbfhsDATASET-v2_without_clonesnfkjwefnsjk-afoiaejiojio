//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <curl/curl.h>

// An artistic representation of a URL
#define URL_ART                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                         \
  " _    _   _   _   _    _  _    _   _   _   _  _   _   _       _   _   _   _   _   _   _   _   _   _   _   _   _   _   _         _   _   _  _    _   ____   ______   ____   ______   ____   ______   ____   ______   __\n" \
  "| |  | | | | | | | |  | | | |  | | | | | | | | | | | | | | |     | | | | | | | | | | | | | | | | | | | | | | | | | | | | | | | |     | | | | | | | |  | | | |__   | | ____| |__   | | ____| |__   | | ____| |__   | | ____| |\n" \
  "| |  | | | | | | | |  | | | |  | | | | | | | | | | | | | | |     | | | | | | | | | | | | | | | | | | | | | | | | | | | | | | | | |     | | | | | | | |  | | |   /   | | ____|   /   | | ____|   /   | | ____|   /   | | ____| |\n" \
  "| |  | | | | | | | |  | | | |  | | | | | | | | | | | | | | |     | | | | | | | | | | | | | | | | | | | | | | | | | | | | | | | | |     | | | | | | | |  | | |  /   / | | ____|  /   / | | ____|  /   / | | ____|  /   / | | ____| |\n" \
  "| |__| | | | | | | |__| | | |__| | | | | | | | | | | | | | |_____| |_| |_| |_| |_| |_| |_| |_| |_| |_| |_| |_| |_| |_| |_| |_| |_____| |_| |_| |_| |__| |_| /   /  | | ____| /   /  | | ____| /   /  | | ____| /   /  | | ____| |\n" \
  " \\____/  \\_/  \\_/  \\____/  \\____/  \\_/  \\_/  \\_/  \\_/  \\_/     \\___/ \\___/ \\___/ \\___/ \\___/ \\___/ \\___/ \\___/ \\___/ \\___/ \\___/ \\___/     \\___/ \\___/ \\____/  \\___/   /    \\_/    /   /    \\_/    /   /    \\_/    /   /    \\_/    /  |\n" \
  "                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        "

// A colorful array of HTTP status codes
#define HTTP_STATUS_COLORS                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    \
  "[\033[0;32m200\033[0m, \033[0;33m301\033[0m, \033[0;33m302\033[0m, \033[0;35m404\033[0m, \033[0;35m500\033[0m, \033[0;35m503\033[0m]"

// A poetic definition of a website uptime monitor
#define WEBSITE_UPTIME_MONITOR                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               \
  "An ethereal sentinel, ever watchful,\n" \
  "Guarding the digital realm, unwavering.\n" \
  "With each beat of time, it takes its flight,\n" \
  "Verifying the pulse of websites, day and night."

// The main function, an ode to website uptime monitoring
int main(int argc, char **argv) {
  // Initialize the website uptime monitor
  CURL *curl = curl_easy_init();
  if (!curl) {
    printf("CURL initialization failed. Aborting mission.\n");
    return EXIT_FAILURE;
  }

  // Set the URL to be monitored
  if (argc < 2) {
    printf("No URL provided. Please specify the URL to monitor.\n");
    return EXIT_FAILURE;
  }
  char *url = argv[1];

  // Configure the CURL request
  curl_easy_setopt(curl, CURLOPT_URL, url);
  curl_easy_setopt(curl, CURLOPT_NOBODY, 1); // No need to download the content, just check the status code
  curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 10); // 10-second timeout for connection
  curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10); // 10-second timeout for response

  // Prepare the canvas for painting the results
  char *result = malloc(100);
  if (!result) {
    printf("Memory allocation failed. Canvas remains blank.\n");
    return EXIT_FAILURE;
  }

  // Start the monitoring loop
  while (1) {
    // Fetch the website's status code
    CURLcode res = curl_easy_perform(curl);
    long http_status_code;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_status_code);

    // Paint the canvas with the results
    sprintf(result, "Website %s is currently %s (%s).", url, HTTP_STATUS_COLORS, http_status_code);

    // Display the masterpiece
    printf("%s\n", result);

    // Wait before the next brushstroke
    sleep(60);
  }

  // Cleanup after the artistic endeavor
  free(result);
  curl_easy_cleanup(curl);

  return EXIT_SUCCESS;
}