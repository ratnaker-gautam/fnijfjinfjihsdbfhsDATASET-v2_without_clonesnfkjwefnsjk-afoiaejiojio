//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define LOG_FILE "event_log.txt"
#define MAX_EVENT_LENGTH 256

// Function to get the current timestamp as a string
void get_timestamp(char *buffer, size_t length) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(buffer, length, "[%Y-%m-%d %H:%M:%S] ", t);
}

// Function to log an event
void log_event(const char *event_message) {
    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        perror("Could not open log file");
        return;
    }

    char timestamp[30];
    get_timestamp(timestamp, sizeof(timestamp));

    fprintf(log_file, "%s%s\n", timestamp, event_message);
    fclose(log_file);
}

// Function to simulate different events
void simulate_event(int event_number) {
    char event_message[MAX_EVENT_LENGTH];
    
    switch (event_number) {
        case 1:
            snprintf(event_message, sizeof(event_message), "INFO: Application started.");
            break;
        case 2:
            snprintf(event_message, sizeof(event_message), "WARNING: Low memory detected.");
            break;
        case 3:
            snprintf(event_message, sizeof(event_message), "ERROR: Unable to connect to server.");
            break;
        case 4:
            snprintf(event_message, sizeof(event_message), "INFO: User logged in.");
            break;
        case 5:
            snprintf(event_message, sizeof(event_message), "INFO: User logged out.");
            break;
        default:
            snprintf(event_message, sizeof(event_message), "UNKNOWN: Unrecognized event.");
            break;
    }

    log_event(event_message);
}

// Function to simulate an event generator
void event_generator() {
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        int event_number = rand() % 6; // Generate a random event number between 0 and 5
        simulate_event(event_number);
        sleep(1); // Pause for 1 second between events
    }
}

// Function to read and display the log file
void display_log() {
    FILE *log_file = fopen(LOG_FILE, "r");
    if (log_file == NULL) {
        perror("Could not open log file");
        return;
    }

    char line[512];
    printf("\n=== Event Log ===\n");
    while (fgets(line, sizeof(line), log_file)) {
        printf("%s", line);
    }
    printf("==================\n");
    fclose(log_file);
}

int main() {
    event_generator();
    display_log();
    return 0;
}