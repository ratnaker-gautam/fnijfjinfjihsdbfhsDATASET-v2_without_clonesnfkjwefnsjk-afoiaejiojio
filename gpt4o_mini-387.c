//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>

#define LOG_FILE "uptime_log.txt"
#define MAX_URL_LENGTH 256
#define CHECK_INTERVAL 10 // Interval in seconds

// Function to log the uptime status
void log_status(const char* url, int is_up) {
    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        perror("Failed to open log file");
        return;
    }
    time_t now = time(NULL);
    fprintf(log_file, "[%s] %s is %s\n", ctime(&now), url, is_up ? "UP" : "DOWN");
    fclose(log_file);
}

// Function to check the website's availability
int check_website(const char* url) {
    CURL *curl;
    CURLcode res;
    
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L); // Timeout after 10 seconds

        // Perform the request, res will get the return code
        res = curl_easy_perform(curl);
        
        // Check for errors
        if(res != CURLE_OK) {
            curl_easy_cleanup(curl);
            curl_global_cleanup();
            return 0; // Website is down
        }

        long response_code;
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
        curl_easy_cleanup(curl);
        curl_global_cleanup();

        return (response_code == 200) ? 1 : 0; // Return 1 if it's up, 0 if not
    }

    curl_global_cleanup();
    return 0; // Default to down if curl fails
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <URL>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    char url[MAX_URL_LENGTH];
    snprintf(url, MAX_URL_LENGTH, "%s", argv[1]);
    
    // Monitor the website indefinitely
    while (1) {
        int is_up = check_website(url);
        log_status(url, is_up);
        sleep(CHECK_INTERVAL);
    }

    return EXIT_SUCCESS;
}