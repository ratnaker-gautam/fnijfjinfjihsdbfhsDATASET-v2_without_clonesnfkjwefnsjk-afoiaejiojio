//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <errno.h>

#define MAX_EVENT_LENGTH 256
#define LOG_FILE "event_log.txt"

// Function declarations
void log_event(const char *event);
void get_timestamp(char *buffer, size_t size);
void sanitize_input(char *input);
void run_event_logger();

int main() {
    run_event_logger();
    return 0;
}

// Function to log an event to the log file
void log_event(const char *event) {
    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        perror("Error opening log file");
        exit(EXIT_FAILURE);
    }

    char timestamp[20];
    get_timestamp(timestamp, sizeof(timestamp));

    fprintf(log_file, "[%s] %s\n", timestamp, event);

    if (fclose(log_file) != 0) {
        perror("Error closing log file");
    }
}

// Function to get the current timestamp
void get_timestamp(char *buffer, size_t size) {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(buffer, size, "%Y-%m-%d %H:%M:%S", tm_info);
}

// Function to sanitize user input to prevent buffer overflow
void sanitize_input(char *input) {
    char *newline_position = strchr(input, '\n');
    if (newline_position) {
        *newline_position = '\0';
    }
}

// Function to run the event logger
void run_event_logger() {
    char event[MAX_EVENT_LENGTH];

    printf("Welcome to the Secure Event Logger.\n");
    printf("Enter 'exit' to quit the logger.\n");

    while (1) {
        printf("Enter an event to log: ");
        if (fgets(event, sizeof(event), stdin) == NULL) {
            perror("Error reading input");
            continue;
        }

        sanitize_input(event);

        if (strcmp(event, "exit") == 0) {
            printf("Exiting the logger.\n");
            break;
        }

        log_event(event);
        printf("Event logged: %s\n", event);
    }
}