//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <curl/curl.h>

#define URL "http://example.com"
#define CHECK_INTERVAL 60 // seconds
#define LOG_FILE "uptime_log.csv"
#define MAX_RETRIES 5

typedef struct {
    time_t timestamp;
    int status_code;
    int retries;
} UptimeEntry;

void log_entry(UptimeEntry entry) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        perror("Failed to open log file");
        return;
    }
    fprintf(file, "%ld,%d,%d\n", entry.timestamp, entry.status_code, entry.retries);
    fclose(file);
}

size_t write_callback(void *ptr, size_t size, size_t nmemb, void *userdata) {
    return size * nmemb; // We don't need the response body
}

int check_website(const char *url) {
    CURL *curl;
    CURLcode res;
    long response_code;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        curl_easy_setopt(curl, CURLOPT_FAILONERROR, 1L);

        res = curl_easy_perform(curl);
        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
            curl_easy_cleanup(curl);
            return -1; // Error
        }

        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
        curl_easy_cleanup(curl);
        return (int)response_code; // Return HTTP status code
    }
    return -1; // CURL Init failed
}

void generate_report() {
    FILE *file = fopen(LOG_FILE, "r");
    if (file == NULL) {
        perror("Failed to open log file for report");
        return;
    }

    char line[256];
    int total_checks = 0, successful_checks = 0;
    while (fgets(line, sizeof(line), file)) {
        total_checks++;
        char *token = strtok(line, ",");
        token = strtok(NULL, ",");
        int status_code = atoi(token);
        if (status_code == 200) {
            successful_checks++;
        }
    }
    fclose(file);

    if (total_checks > 0) {
        printf("Uptime Report:\n");
        printf("Total checks: %d\n", total_checks);
        printf("Successful checks: %d\n", successful_checks);
        printf("Uptime: %.2f%%\n", (successful_checks / (float)total_checks) * 100);
    } else {
        printf("No checks recorded yet.\n");
    }
}

int main() {
    int retry_count = 0;
    int status_code;
    UptimeEntry entry;

    // Header for CSV log file
    FILE *file = fopen(LOG_FILE, "w");
    if (file != NULL) {
        fprintf(file, "Timestamp,StatusCode,Retries\n");
        fclose(file);
    }

    while (1) {
        status_code = check_website(URL);
        entry.timestamp = time(NULL);
        entry.status_code = status_code;
        entry.retries = retry_count;

        log_entry(entry);

        if (status_code == 200) {
            printf("Website is up! Status code: %d\n", status_code);
            retry_count = 0; // Reset retries on success
        } else {
            printf("Website is down! Status code: %d. Retrying...\n", status_code);
            retry_count++;
            if (retry_count >= MAX_RETRIES) {
                printf("Max retries reached. Tracking failure...\n");
            }
        }

        sleep(CHECK_INTERVAL);
    }

    return 0;
}