//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define LOG_FILE "event_log.txt"
#define MAX_EVENT_SIZE 256
#define DATE_SIZE 20

void log_event(const char *event);
void get_current_time(char *buffer, size_t size);
void display_log();

int main() {
    char command[MAX_EVENT_SIZE];
    
    while (1) {
        printf("Enter an event to log (or 'exit' to quit, 'show' to display log): ");
        fgets(command, sizeof(command), stdin);
        
        // Remove newline character
        command[strcspn(command, "\n")] = 0;

        if (strcmp(command, "exit") == 0) {
            break;
        } else if (strcmp(command, "show") == 0) {
            display_log();
        } else {
            log_event(command);
            printf("Event logged: %s\n", command);
        }
    }

    return 0;
}

// Function to log an event with the current time
void log_event(const char *event) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        perror("Could not open log file");
        exit(EXIT_FAILURE);
    }

    char current_time[DATE_SIZE];
    get_current_time(current_time, sizeof(current_time));

    fprintf(file, "[%s] %s\n", current_time, event);
    fclose(file);
}

// Function to get the current time in a specific format
void get_current_time(char *buffer, size_t size) {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(buffer, size, "%Y-%m-%d %H:%M:%S", tm_info);
}

// Function to display the contents of the log file
void display_log() {
    FILE *file = fopen(LOG_FILE, "r");
    if (file == NULL) {
        perror("Could not open log file");
        return;
    }

    char line[MAX_EVENT_SIZE + DATE_SIZE + 10]; // Extra space for brackets and newline
    printf("\n--- Event Log ---\n");
    while (fgets(line, sizeof(line), file) != NULL) {
        printf("%s", line);
    }

    fclose(file);
    printf("------------------\n\n");
}