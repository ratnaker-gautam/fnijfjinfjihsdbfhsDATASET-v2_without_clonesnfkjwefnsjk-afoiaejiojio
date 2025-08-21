//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#define BUFFER_SIZE 128
#define TARGET_URL "http://example.com"
#define CHECK_INTERVAL 5 // in seconds
#define MAX_CHECKS 10

typedef enum {
    UP,
    DOWN,
    UNKNOWN
} Status;

// Function prototypes
Status check_website(const char* url);
void log_status(Status status, time_t current_time);
const char *status_to_string(Status status);

int main() {
    Status current_status = UNKNOWN;
    time_t current_time;

    printf("Website Uptime Monitor Starting...\n");
    
    for (int i = 0; i < MAX_CHECKS; i++) {
        current_time = time(NULL);
        current_status = check_website(TARGET_URL);
        log_status(current_status, current_time);
        sleep(CHECK_INTERVAL);
    }

    printf("Monitoring completed.\n");
    return 0;
}

Status check_website(const char* url) {
    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "curl -s --head --request GET %s | grep 'HTTP/' | awk '{print $2}'", url);
    FILE *fp;
    char response[BUFFER_SIZE];

    fp = popen(command, "r");
    if (fp == NULL) {
        return UNKNOWN;
    }

    if (fgets(response, sizeof(response), fp) != NULL) {
        if (strstr(response, "200")) {
            pclose(fp);
            return UP;
        } else {
            pclose(fp);
            return DOWN;
        }
    }
    pclose(fp);
    return UNKNOWN;
}

void log_status(Status status, time_t current_time) {
    struct tm* local_time = localtime(&current_time);
    char time_buffer[20];
    strftime(time_buffer, sizeof(time_buffer), "%Y-%m-%d %H:%M:%S", local_time);

    printf("[%s] Status: %s\n", time_buffer, status_to_string(status));
}

const char *status_to_string(Status status) {
    switch (status) {
        case UP:
            return "UP";
        case DOWN:
            return "DOWN";
        case UNKNOWN:
        default:
            return "UNKNOWN";
    }
}