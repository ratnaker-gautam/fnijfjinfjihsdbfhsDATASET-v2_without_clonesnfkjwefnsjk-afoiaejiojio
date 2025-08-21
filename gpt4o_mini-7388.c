//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define LOG_FILE "event_log.txt"
#define MAX_EVENTS 100

typedef struct {
    time_t timestamp;
    char event[256];
} Event;

Event eventList[MAX_EVENTS];
int eventCount = 0;

// Function to get the current formatted time
void current_time(char *buffer, size_t size) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(buffer, size, "%Y-%m-%d %H:%M:%S", t);
}

// Function to log an event
void log_event(const char *event_description) {
    if (eventCount >= MAX_EVENTS) {
        printf("Log limit reached! Can't log more events.\n");
        return;
    }
    eventList[eventCount].timestamp = time(NULL);
    strncpy(eventList[eventCount].event, event_description, sizeof(eventList[eventCount].event) - 1);
    eventList[eventCount].event[sizeof(eventList[eventCount].event) - 1] = '\0'; // null-terminate

    eventCount++;
    printf("Event logged: %s\n", event_description);
}

// Function to write log to a file
void write_log_to_file() {
    FILE *file = fopen(LOG_FILE, "a");
    if (!file) {
        perror("Failed to open log file");
        return;
    }
    for (int i = 0; i < eventCount; i++) {
        char time_buffer[20];
        current_time(time_buffer, sizeof(time_buffer));
        fprintf(file, "[%s] %s\n", time_buffer, eventList[i].event);
    }
    fclose(file);
}

// Function to print all logged events
void print_events() {
    printf("Logged Events:\n");
    for (int i = 0; i < eventCount; i++) {
        char time_buffer[20];
        current_time(time_buffer, sizeof(time_buffer));
        printf("[%s] %s\n", time_buffer, eventList[i].event);
    }
}

// Utility function to clear the logged events
void clear_events() {
    memset(eventList, 0, sizeof(eventList));
    eventCount = 0;
    printf("Event log cleared.\n");
}

// Entry point to the application
int main() {
    char choice[10];
    char description[256];

    while (1) {
        printf("Event Logger Menu:\n");
        printf("1. Log Event\n");
        printf("2. View Events\n");
        printf("3. Write Log to File\n");
        printf("4. Clear Events\n");
        printf("5. Exit\n");
        printf("Select an option: ");
        fgets(choice, sizeof(choice), stdin);
        
        int option = atoi(choice);
        
        switch (option) {
            case 1:
                printf("Enter event description: ");
                fgets(description, sizeof(description), stdin);
                description[strcspn(description, "\n")] = 0; // Remove newline
                log_event(description);
                break;
            case 2:
                print_events();
                break;
            case 3:
                write_log_to_file();
                break;
            case 4:
                clear_events();
                break;
            case 5:
                write_log_to_file(); // Make sure to write before exiting
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid option, please try again.\n");
        }
    }

    return 0;
}