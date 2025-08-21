//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <time.h>

#define LOGFILE "uptime_log.txt"
#define CHECK_INTERVAL 5 // in seconds

// Function to log the results
void log_result(const char *url, const char *status) {
    FILE *log_file = fopen(LOGFILE, "a");
    if (log_file == NULL) {
        perror("Error opening log file");
        return;
    }

    time_t current_time = time(NULL);
    fprintf(log_file, "[%s] %s - %s\n", ctime(&current_time), url, status);
    fclose(log_file);
}

// Function to check website status
int check_website(const char *url) {
    CURL *curl;
    CURLcode res;
    long response_code;

    curl = curl_easy_init();
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1); // We don't need the body, just the status code

        // Perform the request
        res = curl_easy_perform(curl);
        if (res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
            curl_easy_cleanup(curl);
            return 0; // Site is down or error occurred
        }

        // Get the HTTP response code
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
        curl_easy_cleanup(curl);
        
        // Check if we received a 200 OK response
        return (response_code == 200);
    }
    return 0; // Curl initialization failed
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <URL>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *url = argv[1];
    while (1) {
        int is_up = check_website(url);
        const char *status = is_up ? "UP" : "DOWN";

        // Log the result
        log_result(url, status);
        printf("%s is %s\n", url, status);

        // Wait for the specified interval before checking again
        sleep(CHECK_INTERVAL);
    }

    return EXIT_SUCCESS;
}