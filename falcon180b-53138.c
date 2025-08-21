//Falcon-180B DATASET v1.0 Category: System event logger ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>
#include <limits.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 1000

// Log entry structure
typedef struct {
    char message[MAX_LOG_ENTRY_LENGTH];
    time_t timestamp;
} LogEntry;

// Function to log an entry
void log_entry(const char* message) {
    LogEntry entry;
    strncpy(entry.message, message, MAX_LOG_ENTRY_LENGTH - 1);
    entry.message[MAX_LOG_ENTRY_LENGTH - 1] = '\0';
    time(&entry.timestamp);
    FILE* log_file = fopen("event_log.txt", "a");
    if (log_file!= NULL) {
        fprintf(log_file, "%s - %ld\n", entry.message, entry.timestamp);
        fclose(log_file);
    }
}

// Function to display the log
void display_log() {
    FILE* log_file = fopen("event_log.txt", "r");
    if (log_file!= NULL) {
        char line[MAX_LOG_ENTRY_LENGTH];
        while (fgets(line, MAX_LOG_ENTRY_LENGTH, log_file)!= NULL) {
            printf("%s", line);
        }
        fclose(log_file);
    }
}

int main() {
    srand(time(NULL));
    int choice;
    do {
        printf("\nEvent Logger Menu:\n");
        printf("1. Log an event\n");
        printf("2. Display the log\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                // Log a random event
                int event_type = rand() % 5;
                switch (event_type) {
                    case 0:
                        log_entry("System started");
                        break;
                    case 1:
                        log_entry("User logged in");
                        break;
                    case 2:
                        log_entry("File uploaded");
                        break;
                    case 3:
                        log_entry("Database query executed");
                        break;
                    case 4:
                        log_entry("System shutdown");
                        break;
                    default:
                        log_entry("Unknown event");
                        break;
                }
                break;
            case 2:
                display_log();
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice!= 3);
    return 0;
}