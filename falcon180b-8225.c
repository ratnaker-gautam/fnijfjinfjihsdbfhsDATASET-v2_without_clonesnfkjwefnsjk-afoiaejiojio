//Falcon-180B DATASET v1.0 Category: System event logger ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LOG_SIZE 4096
#define LOG_FILE "event_log.txt"

// Function prototypes
void log_event(char* event);
void print_log();

int main() {
    setbuf(stdout, NULL); // Disable output buffering
    setbuf(stdin, NULL); // Disable input buffering

    FILE* log_file = fopen(LOG_FILE, "a+");
    if (log_file == NULL) {
        printf("Error: Could not open log file '%s'.\n", LOG_FILE);
        return 1;
    }

    char input[MAX_LOG_SIZE];
    while (fgets(input, MAX_LOG_SIZE, stdin)!= NULL) {
        log_event(input);
    }

    fclose(log_file);
    print_log();

    return 0;
}

// Logs an event to the log file
void log_event(char* event) {
    time_t now = time(NULL);
    struct tm* tm = localtime(&now);
    char timestamp[32];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", tm);

    fprintf(stdout, "Logged event: %s\n", event);
    fprintf(stdout, "Timestamp: %s\n", timestamp);

    FILE* log_file = fopen(LOG_FILE, "a");
    if (log_file!= NULL) {
        fprintf(log_file, "%s - %s\n", timestamp, event);
        fclose(log_file);
    }
}

// Prints the log file contents to the console
void print_log() {
    FILE* log_file = fopen(LOG_FILE, "r");
    if (log_file!= NULL) {
        char line[MAX_LOG_SIZE];
        while (fgets(line, MAX_LOG_SIZE, log_file)!= NULL) {
            printf("%s", line);
        }
        fclose(log_file);
    } else {
        printf("Error: Could not open log file '%s'.\n", LOG_FILE);
    }
}