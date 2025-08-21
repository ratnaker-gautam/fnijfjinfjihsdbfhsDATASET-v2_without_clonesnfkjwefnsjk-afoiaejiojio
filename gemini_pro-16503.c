//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/timeb.h>
#include <stdbool.h>

// Custom data structure to hold website information
typedef struct website {
    char* url;
    int status_code;
    struct timeb last_checked;
} website;

// Function to check the status code of a website
int check_website(website* site) {
    // Placeholder code to simulate a website check
    site->status_code = 200;
    return site->status_code;
}

// Function to format the current time as a string
char* get_current_time() {
    struct tm *timeinfo;
    time_t now;
    time(&now);
    timeinfo = localtime(&now);
    return asctime(timeinfo);
}

// Function to run the website uptime monitor
void run_uptime_monitor() {
    // Initialize an array of websites to monitor
    website websites[] = {
        {"https://example.com", 0, {0, 0}},
        {"https://www.google.com", 0, {0, 0}},
        {"https://www.facebook.com", 0, {0, 0}}
    };

    // Continuously monitor the websites
    while (true) {
        // Get the current time
        char* current_time = get_current_time();

        // Check the status code of each website
        for (int i = 0; i < 3; i++) {
            websites[i].status_code = check_website(&websites[i]);
        }

        // Print the status of each website
        printf("Website Uptime Monitor - %s\n", current_time);
        for (int i = 0; i < 3; i++) {
            printf(" - %s: %d\n", websites[i].url, websites[i].status_code);
        }

        // Sleep for 1 minute before checking the websites again
        sleep(60);
    }
}

int main() {
    run_uptime_monitor();
    return 0;
}