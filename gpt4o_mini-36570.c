//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <unistd.h>
#include <time.h>

#define URL "http://example.com" // Replace with the website you want to monitor
#define LOGFILE "uptime_log.txt"
#define SLEEP_INTERVAL 60 // seconds

void log_uptime(const char *url, int status_code) {
    FILE *file = fopen(LOGFILE, "a");
    if (file == NULL) {
        perror("Error while opening log file");
        return;
    }

    time_t now = time(NULL);
    fprintf(file, "[%s] %s: %d\n", ctime(&now), url, status_code);
    fclose(file);
}

int check_website(const char *url) {
    CURL *curl;
    CURLcode res;
    long response_code;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // We only need the response code
        res = curl_easy_perform(curl);
        
        if (res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
            curl_easy_cleanup(curl);
            return -1; // Error
        }

        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
        curl_easy_cleanup(curl);
        return (int)response_code; // Return the HTTP response code
    }
    return -1; // Initialization error
}

int main() {
    int response_code;

    while (1) {
        response_code = check_website(URL);
        if (response_code >= 200 && response_code < 400) {
            printf("Website is up! Status: %d\n", response_code);
        } else {
            printf("Website is down or unreachable! Status: %d\n", response_code);
        }

        log_uptime(URL, response_code);
        sleep(SLEEP_INTERVAL);
    }

    return 0;
}