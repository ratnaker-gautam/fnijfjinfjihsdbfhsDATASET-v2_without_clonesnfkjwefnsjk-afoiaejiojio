//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <curl/easy.h>

// Define the maximum number of URLs to monitor
#define MAX_URLS 10

// Define the maximum length of a URL
#define MAX_URL_LENGTH 256

// Define the interval between checks in seconds
#define CHECK_INTERVAL 60

// Define the timeout for each check in seconds
#define CHECK_TIMEOUT 10

// Define the maximum number of retries for each check
#define MAX_RETRIES 3

// Define the minimum acceptable response time in milliseconds
#define MIN_ACCEPTABLE_RESPONSE_TIME 200

// Define the maximum acceptable response time in milliseconds
#define MAX_ACCEPTABLE_RESPONSE_TIME 1000

// Define the path to the log file
#define LOG_FILE "uptime.log"

// Define the format of the log file
#define LOG_FORMAT "%s %s %d %d %d\n"

// Define the colors for the log file
#define LOG_COLOR_GREEN "\033[0;32m"
#define LOG_COLOR_RED "\033[0;31m"
#define LOG_COLOR_YELLOW "\033[0;33m"
#define LOG_COLOR_RESET "\033[0m"

// Define the struct to store the URL and its status
typedef struct {
    char url[MAX_URL_LENGTH];
    int status;
    int response_time;
    int retries;
} url_status;

// Define the struct to store the list of URLs
typedef struct {
    url_status urls[MAX_URLS];
    int count;
} url_list;

// Define the function to check the status of a URL
int check_url(url_status *url) {
    CURL *curl;
    CURLcode res;
    double start_time;
    double end_time;
    long response_code;
    long response_time;

    // Initialize the CURL handle
    curl = curl_easy_init();
    if (!curl) {
        return -1;
    }

    // Set the URL to check
    curl_easy_setopt(curl, CURLOPT_URL, url->url);

    // Set the timeout for the check
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, CHECK_TIMEOUT);

    // Set the maximum number of retries for the check
    curl_easy_setopt(curl, CURLOPT_MAXREDIRS, MAX_RETRIES);

    // Perform the check
    res = curl_easy_perform(curl);

    // Get the response code
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);

    // Get the response time
    curl_easy_getinfo(curl, CURLINFO_TOTAL_TIME, &response_time);

    // Convert the response time from seconds to milliseconds
    response_time *= 1000;

    // Clean up the CURL handle
    curl_easy_cleanup(curl);

    // Check the response code
    if (res != CURLE_OK || response_code != 200) {
        return -1;
    }

    // Check the response time
    if (response_time < MIN_ACCEPTABLE_RESPONSE_TIME || response_time > MAX_ACCEPTABLE_RESPONSE_TIME) {
        return -1;
    }

    // Set the status of the URL
    url->status = 1;

    // Set the response time of the URL
    url->response_time = response_time;

    // Reset the number of retries for the URL
    url->retries = 0;

    return 0;
}

// Define the function to log the status of a URL
void log_url(url_status *url) {
    FILE *fp;

    // Open the log file
    fp = fopen(LOG_FILE, "a");
    if (!fp) {
        return;
    }

    // Format the log message
    char log_message[256];
    sprintf(log_message, LOG_FORMAT, url->url, url->status ? LOG_COLOR_GREEN "UP" LOG_COLOR_RESET : LOG_COLOR_RED "DOWN" LOG_COLOR_RESET, url->response_time, url->retries, url->retries >= MAX_RETRIES ? 1 : 0);

    // Write the log message to the log file
    fprintf(fp, log_message);

    // Close the log file
    fclose(fp);
}

// Define the main function
int main() {
    // Initialize the CURL library
    curl_global_init(CURL_GLOBAL_ALL);

    // Initialize the list of URLs
    url_list urls;
    urls.count = 0;

    // Add the URLs to the list
    strcpy(urls.urls[0].url, "https://www.google.com");
    strcpy(urls.urls[1].url, "https://www.facebook.com");
    strcpy(urls.urls[2].url, "https://www.youtube.com");
    strcpy(urls.urls[3].url, "https://www.amazon.com");
    strcpy(urls.urls[4].url, "https://www.wikipedia.org");
    strcpy(urls.urls[5].url, "https://www.twitter.com");
    strcpy(urls.urls[6].url, "https://www.instagram.com");
    strcpy(urls.urls[7].url, "https://www.netflix.com");
    strcpy(urls.urls[8].url, "https://www.apple.com");
    strcpy(urls.urls[9].url, "https://www.microsoft.com");

    // Set the count of URLs
    urls.count = 10;

    // Loop forever
    while (1) {
        // Check the status of each URL
        for (int i = 0; i < urls.count; i++) {
            check_url(&urls.urls[i]);
            log_url(&urls.urls[i]);
        }

        // Sleep for the specified interval
        sleep(CHECK_INTERVAL);
    }

    // Clean up the CURL library
    curl_global_cleanup();

    return 0;
}