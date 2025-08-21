//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define LOG_FILE "eventlog.txt"
#define MAX_EVENTS 100
#define EVENT_DESCRIPTION_SIZE 256

typedef struct {
    time_t timestamp;
    char description[EVENT_DESCRIPTION_SIZE];
} Event;

typedef struct {
    Event events[MAX_EVENTS];
    int count;
} EventLog;

// Function prototypes
void initializeLog(EventLog *log);
void logEvent(EventLog *log, const char *description);
void displayLog(const EventLog *log);
void saveLogToFile(const EventLog *log, const char *filename);
void loadLogFromFile(EventLog *log, const char *filename);
void showMenu();

int main() {
    EventLog log;
    initializeLog(&log);
    loadLogFromFile(&log, LOG_FILE);

    int choice;
    char description[EVENT_DESCRIPTION_SIZE];

    while (1) {
        showMenu();
        printf("Select an option: ");
        scanf("%d", &choice);
        getchar(); // Consume newline

        switch (choice) {
            case 1:
                printf("Enter event description: ");
                fgets(description, EVENT_DESCRIPTION_SIZE, stdin);
                description[strcspn(description, "\n")] = 0; // Remove newline
                logEvent(&log, description);
                saveLogToFile(&log, LOG_FILE);
                break;
            case 2:
                displayLog(&log);
                break;
            case 3:
                printf("Exiting the event logger system. Goodbye, Data Sentinel!\n");
                exit(EXIT_SUCCESS);
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }
    }

    return 0;
}

void initializeLog(EventLog *log) {
    log->count = 0;
    printf("** Event Logger Initialized for intergalactic travels. **\n");
}

void logEvent(EventLog *log, const char *description) {
    if (log->count < MAX_EVENTS) {
        log->events[log->count].timestamp = time(NULL);
        snprintf(log->events[log->count].description, EVENT_DESCRIPTION_SIZE, "%s", description);
        log->count++;
        printf("Event logged successfully.\n");
    } else {
        printf("Log capacity reached. Unable to log new event.\n");
    }
}

void displayLog(const EventLog *log) {
    printf("\n--- Event Log ---\n");
    for (int i = 0; i < log->count; i++) {
        char time_str[26];
        ctime_r(&log->events[i].timestamp, time_str);
        time_str[strcspn(time_str, "\n")] = 0; // Remove newline
        printf("[%s] - %s\n", time_str, log->events[i].description);
    }
    printf("------------------\n");
}

void saveLogToFile(const EventLog *log, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Could not open log file for writing");
        return;
    }
    
    for (int i = 0; i < log->count; i++) {
        fprintf(file, "%ld#%s\n", log->events[i].timestamp, log->events[i].description);
    }
    
    fclose(file);
}

void loadLogFromFile(EventLog *log, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("No existing log file found. Starting a new log.\n");
        return;
    }

    while (fgets(log->events[log->count].description, EVENT_DESCRIPTION_SIZE, file) && log->count < MAX_EVENTS) {
        char *token = strtok(log->events[log->count].description, "#");
        if (token) {
            log->events[log->count].timestamp = atol(token);
            strncpy(log->events[log->count].description, strtok(NULL, "\n"), EVENT_DESCRIPTION_SIZE);
            log->count++;
        }
    }
    
    fclose(file);
}

void showMenu() {
    printf("\n=====================\n");
    printf("  Event Logger Menu  \n");
    printf("=====================\n");
    printf("1. Log a new event\n");
    printf("2. Display event log\n");
    printf("3. Exit\n");
    printf("=====================\n");
}