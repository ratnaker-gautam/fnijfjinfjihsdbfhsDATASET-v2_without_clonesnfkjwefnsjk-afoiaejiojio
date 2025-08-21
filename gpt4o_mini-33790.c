//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>

#define MAX_URLS 100
#define MAX_LENGTH 256
#define SLEEP_INTERVAL 5

// Function to check the status of a website
int check_website(const char *url) {
    CURL *curl;
    CURLcode res;
    long response_code;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // We don't need the body
        res = curl_easy_perform(curl);
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
        curl_easy_cleanup(curl);

        if(res == CURLE_OK && response_code >= 200 && response_code < 400) {
            return 1; // Website is up
        } else {
            return 0; // Website is down or error occurred
        }
    }
    return 0; // If curl initialization fails
}

// Function to log the uptime status
void log_status(const char *url, int status) {
    FILE *file = fopen("uptime_log.txt", "a");
    if (file) {
        fprintf(file, "Website: %s is %s\n", url, status ? "UP" : "DOWN");
        fclose(file);
    } else {
        printf("Error opening log file!\n");
    }
}

// Function to read URLs from a file
int read_urls(const char *filename, char urls[MAX_URLS][MAX_LENGTH]) {
    FILE *file = fopen(filename, "r");
    int count = 0;

    if (file) {
        while (fgets(urls[count], MAX_LENGTH, file) && count < MAX_URLS) {
            // Remove newline character
            urls[count][strcspn(urls[count], "\n")] = 0;
            count++;
        }
        fclose(file);
    } else {
        printf("Error opening URL file!\n");
        return -1;
    }
    return count; // Return the number of URLs read
}

// Mathematical Style: Function simulating a simple uptime monitoring algorithm
void uptime_monitor(const char *filename) {
    char urls[MAX_URLS][MAX_LENGTH];
    int num_urls = read_urls(filename, urls);
    
    if (num_urls < 0) {
        return; // Error reading URLs
    }

    int uptime_count[MAX_URLS] = {0}; // To keep track of successful uptime checks
    
    while (1) {
        for (int i = 0; i < num_urls; i++) {
            int status = check_website(urls[i]);
            log_status(urls[i], status);
            uptime_count[i] += status; // Increment uptime count if website is up
            printf("Current uptime count for %s: %d\n", urls[i], uptime_count[i]);
        }
        sleep(SLEEP_INTERVAL); // Sleep for the specified interval
    }
}

// Main function to execute the uptime monitor
int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <urls_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    uptime_monitor(argv[1]); // Start uptime monitor with specified URL file
    return EXIT_SUCCESS;
}