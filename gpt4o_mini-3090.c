//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LOG_FILE "system.log"
#define EVENT_SIZE 256
#define MAX_EVENTS 100
#define THRESHOLD 3

typedef struct {
    time_t timestamp;
    char event[EVENT_SIZE];
} LogEntry;

void log_event(const char *event) {
    FILE *file = fopen(LOG_FILE, "a");
    if (!file) {
        perror("Unable to open log file");
        exit(EXIT_FAILURE);
    }

    time_t now = time(NULL);
    fprintf(file, "%s: %s\n", ctime(&now), event);
    fclose(file);
}

void read_logs(LogEntry *logs, int *log_count) {
    FILE *file = fopen(LOG_FILE, "r");
    if (!file) {
        perror("Unable to open log file");
        exit(EXIT_FAILURE);
    }

    *log_count = 0;
    while (fgets(logs[*log_count].event, EVENT_SIZE, file) && *log_count < MAX_EVENTS) {
        logs[*log_count].timestamp = time(NULL); // Fill timestamp with current time
        (*log_count)++;
    }
    fclose(file);
}

int detect_intrusion(LogEntry *logs, int log_count) {
    int suspicious_attempts = 0;
    
    for (int i = 0; i < log_count; i++) {
        if (strstr(logs[i].event, "unauthorized access") != NULL) {
            suspicious_attempts++;
        }
    }

    return suspicious_attempts >= THRESHOLD;
}

void alert_admin() {
    printf("ALERT: Possible intrusion detected!\n");
    // Implement email or notification system here
}

int main() {
    LogEntry logs[MAX_EVENTS];
    int log_count = 0;
    
    printf("Intrusion Detection System Starting...\n");

    log_event("User1 logged in.");
    log_event("User2 attempted unauthorized access.");
    log_event("User2 attempted unauthorized access.");
    log_event("User2 attempted unauthorized access.");
    log_event("User3 logged out.");
    log_event("User1 logged out.");

    read_logs(logs, &log_count);
    
    if (detect_intrusion(logs, log_count)) {
        alert_admin();
    } else {
        printf("No intrusion detected.\n");
    }

    return 0;
}