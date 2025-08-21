//Falcon-180B DATASET v1.0 Category: System event logger ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LOG_SIZE 1000
#define LOG_FILE "event_log.txt"

typedef struct log_entry {
    time_t timestamp;
    char message[1024];
} log_entry_t;

log_entry_t log_entries[MAX_LOG_SIZE];
int num_entries = 0;

void log_event(char* message) {
    if (num_entries >= MAX_LOG_SIZE) {
        printf("Log is full, cannot add more events.\n");
        return;
    }

    time_t now = time(NULL);
    strncpy(log_entries[num_entries].message, message, sizeof(log_entries[num_entries].message));
    log_entries[num_entries].timestamp = now;
    num_entries++;
}

void print_log() {
    FILE* log_file = fopen(LOG_FILE, "w");
    if (log_file == NULL) {
        printf("Could not open log file.\n");
        return;
    }

    for (int i = 0; i < num_entries; i++) {
        fprintf(log_file, "%s - %s\n", ctime(&log_entries[i].timestamp), log_entries[i].message);
    }

    fclose(log_file);
}

int main() {
    log_event("Program started");

    int choice;
    do {
        printf("\nChoose an option:\n");
        printf("1. Log an event\n");
        printf("2. Print log\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char message[1024];
                printf("Enter message: ");
                scanf("%s", message);
                log_event(message);
                break;
            case 2:
                print_log();
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}