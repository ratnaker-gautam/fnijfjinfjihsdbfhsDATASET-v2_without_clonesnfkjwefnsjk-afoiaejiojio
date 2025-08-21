//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_URLS 10
#define URL_LENGTH 256
#define LOG_FILE "uptime_log.txt"

void log_status(const char *url, const char *status) {
    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file) {
        time_t now;
        time(&now);
        fprintf(log_file, "[%s] %s: %s\n", ctime(&now), url, status);
        fclose(log_file);
    } else {
        printf("Could not open log file for writing!\n");
    }
}

int ping(const char *url) {
    char command[URL_LENGTH + 20];
    snprintf(command, sizeof(command), "ping -c 1 -W 1 %s > /dev/null 2>&1", url);
    return system(command);
}

void monitor_websites(const char *urls[], int website_count, int interval) {
    while (1) {
        for (int i = 0; i < website_count; i++) {
            if (ping(urls[i]) == 0) {
                log_status(urls[i], "UP");
                printf("%s is UP\n", urls[i]);
            } else {
                log_status(urls[i], "DOWN");
                printf("%s is DOWN\n", urls[i]);
            }
        }
        printf("Sleeping for %d seconds...\n", interval);
        sleep(interval);
    }
}

int main() {
    const char *websites[MAX_URLS] = {
        "www.google.com",
        "www.github.com",
        "www.stackoverflow.com",
        "www.example.com",
        "www.nonexistentwebsite.xyz",
        // You can add more with care not to exceed MAX_URLS
    };

    // Count of actual websites to monitor
    int count = 5; // Change this count based on the actual websites listed above
    int interval = 10; // Time interval in seconds

    // Create log file
    FILE *init_file = fopen(LOG_FILE, "w");
    if (init_file) {
        fprintf(init_file, "Uptime Log Started:\n");
        fclose(init_file);
    } else {
        printf("Could not create initial log file!\n");
        return 1;
    }

    monitor_websites(websites, count, interval);

    return 0;
}