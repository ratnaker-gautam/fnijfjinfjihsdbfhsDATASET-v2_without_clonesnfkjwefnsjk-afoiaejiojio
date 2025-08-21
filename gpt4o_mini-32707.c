//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>

#define URL "http://example.com"  // Change to the URL you want to monitor
#define SLEEP_INTERVAL 60          // Sleep interval in seconds

void log_status(const char *url, int response_code) {
    FILE *outfile;
    outfile = fopen("uptime_log.txt", "a");
    
    if (outfile == NULL) {
        perror("Error opening log file");
        return;
    }
    
    if (response_code == 200) {
        fprintf(outfile, "[%ld] %s is UP - Response Code: %d\n", time(NULL), url, response_code);
    } else {
        fprintf(outfile, "[%ld] %s is DOWN - Response Code: %d\n", time(NULL), url, response_code);
    }
    
    fclose(outfile);
}

int get_http_response_code(const char *url) {
    CURL *curl;
    CURLcode res;
    long response_code;

    curl = curl_easy_init();
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // We only want the response code
        res = curl_easy_perform(curl);
        
        if (res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
            response_code = -1; // Indicates a failure
        } else {
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
        }

        curl_easy_cleanup(curl);
    } else {
        fprintf(stderr, "Failed to initialize CURL\n");
        response_code = -1; // Indicates a failure
    }

    return (int)response_code;
}

int main(void) {
    while (1) {
        int response_code = get_http_response_code(URL);
        log_status(URL, response_code);
        sleep(SLEEP_INTERVAL); // Wait for the next check
    }

    return 0;
}