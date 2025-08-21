//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <unistd.h>
#include <time.h>

#define MAX_URL_LENGTH 256
#define LOG_FILE "uptime_log.txt"
#define SLEEP_TIME 5
#define MAX_ATTEMPTS 3

void log_status(const char *url, int status, const char *timestamp) {
    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        fprintf(stderr, "Could not open log file for writing.\n");
        return;
    }
    fprintf(log_file, "[%s] URL:%s - Status:%s\n", timestamp, url, status == 0 ? "UP" : "DOWN");
    fclose(log_file);
}

const char* current_time() {
    time_t rawtime;
    struct tm *timeinfo;
    static char buffer[80];

    time(&rawtime);
    timeinfo = localtime(&rawtime);

    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", timeinfo);
    return buffer;
}

int check_website(const char *url) {
    CURL *curl;
    CURLcode res;
    int success = 1;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 5L);
        res = curl_easy_perform(curl);
        if(res != CURLE_OK) {
            success = 0; // The website is down
        }
        curl_easy_cleanup(curl);
    }
    return success;
}

void whimsical_greeting() {
    printf("\n✨ Website Uptime Monitor - Elixir of Reliability! ✨\n");
    printf("🌐 Watch as we keep an eye on your website! 🚀\n");
    printf("Logs will be saved in '%s'. Enjoy the journey!\n\n", LOG_FILE);
}

int main() {
    char url[MAX_URL_LENGTH];
    int status, attempts;

    whimsical_greeting();

    printf("Enter the URL to monitor (e.g., http://example.com): ");
    fgets(url, MAX_URL_LENGTH, stdin);
    url[strcspn(url, "\n")] = 0; // Remove newline character

    while (1) {
        attempts = 0;
        status = 1; // Assume the site is up initially

        while (attempts < MAX_ATTEMPTS) {
            status = check_website(url);
            if (status == 0) {
                printf("💔 Attempt %d: The URL '%s' is DOWN!\n", attempts + 1, url);
                break;
            } else {
                printf("🌟 Attempt %d: The URL '%s' is UP!\n", attempts + 1, url);
            }
            attempts++;
            sleep(SLEEP_TIME);
        }
        
        // Log the result with a beautiful timestamp
        log_status(url, status, current_time());
        
        // A little twinkle before the next attempt
        printf("⚡ Next check will begin shortly... \n\n");
        sleep(SLEEP_TIME);
    }
    
    return 0;
}