//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>

#define MAX_URL_LEN 1024
#define MAX_HISTORY_LEN 100
#define MAX_ATTEMPTS 3

struct url_info {
    char url[MAX_URL_LEN];
    time_t last_checked;
    int status;
    int history[MAX_HISTORY_LEN];
};

struct url_info urls[] = {
    {"https://www.google.com", 0, 0, {0}},
    {"https://www.facebook.com", 0, 0, {0}},
    {"https://www.amazon.com", 0, 0, {0}}
};

int num_urls = sizeof(urls) / sizeof(struct url_info);

int check_url(char *url) {
    int status;

    // Pretend to check the URL and get the status
    status = rand() % 2;

    return status;
}

void update_history(struct url_info *info, int status) {
    int i;

    // Shift the history array to the left
    for (i = MAX_HISTORY_LEN - 1; i > 0; i--) {
        info->history[i] = info->history[i - 1];
    }

    // Add the new status to the beginning of the history array
    info->history[0] = status;
}

void check_urls() {
    int i, status;

    for (i = 0; i < num_urls; i++) {
        // Check if the URL has been checked within the last hour
        if (time(NULL) - urls[i].last_checked < 3600) {
            continue;
        }

        // Check the URL
        status = check_url(urls[i].url);

        // Update the URL's status and history
        urls[i].status = status;
        update_history(&urls[i], status);

        // Update the URL's last checked time
        urls[i].last_checked = time(NULL);
    }
}

void print_report() {
    int i;

    for (i = 0; i < num_urls; i++) {
        printf("%s: %s\n", urls[i].url, urls[i].status ? "UP" : "DOWN");
    }
}

int main() {
    int i, j, status;

    // Initialize the random number generator
    srand(time(NULL));

    // Check the URLs every 5 minutes
    while (1) {
        check_urls();

        // Print the report every hour
        if (time(NULL) % 3600 == 0) {
            print_report();
        }

        // Sleep for 5 minutes
        sleep(300);
    }

    return 0;
}