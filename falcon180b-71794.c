//Falcon-180B DATASET v1.0 Category: System event logger ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LOG_SIZE 1000 // Maximum number of log entries
#define LOG_FILE "event_log.txt" // Name of the log file

// Struct to store event details
typedef struct {
    time_t timestamp;
    char event_type[10];
    char description[100];
} event_t;

// Global variables
FILE *log_file; // Pointer to the log file
int log_count = 0; // Number of log entries

// Function prototypes
void write_to_log(event_t event);
void read_from_log();

// Main function
int main() {
    log_file = fopen(LOG_FILE, "a+"); // Open the log file in append mode
    if (log_file == NULL) {
        printf("Error opening log file.\n");
        exit(1);
    }
    atexit(fclose); // Close the log file on exit

    int choice;
    do {
        printf("\n\nEvent Logger Menu:\n");
        printf("1. Log an event\n");
        printf("2. Read log entries\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            event_t event;
            printf("Enter event type (max 9 characters): ");
            scanf("%s", event.event_type);
            printf("Enter event description (max 99 characters): ");
            scanf("%s", event.description);
            event.timestamp = time(NULL); // Get current timestamp
            write_to_log(event); // Write event to log file
            break;
        case 2:
            read_from_log(); // Read log entries from file
            break;
        case 3:
            printf("Exiting program...\n");
            break;
        default:
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice!= 3);

    return 0;
}

// Function to write an event to the log file
void write_to_log(event_t event) {
    if (log_count >= MAX_LOG_SIZE) {
        printf("Log is full. Cannot log more events.\n");
        return;
    }
    fprintf(log_file, "%s %s %s\n", ctime(&event.timestamp), event.event_type, event.description);
    log_count++;
}

// Function to read log entries from the log file
void read_from_log() {
    rewind(log_file); // Move file pointer to the beginning of the file
    printf("\nLog entries:\n");
    while (fscanf(log_file, "%s %s %s", NULL, NULL, NULL)!= EOF) {
        // Do nothing, just read the log entries
    }
}