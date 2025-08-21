//Falcon-180B DATASET v1.0 Category: System event logger ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LOG_ENTRIES 100
#define LOG_FILE "event_log.txt"

typedef struct {
    char event_type[50];
    char description[200];
    time_t timestamp;
} log_entry;

log_entry log[MAX_LOG_ENTRIES];
int num_entries = 0;

void log_event(char* event_type, char* description) {
    time_t now = time(NULL);
    strcpy(log[num_entries].event_type, event_type);
    strcpy(log[num_entries].description, description);
    log[num_entries].timestamp = now;
    num_entries++;
}

void print_log() {
    FILE* log_file = fopen(LOG_FILE, "w");
    if (log_file == NULL) {
        printf("Error: could not open log file.\n");
        return;
    }

    fprintf(log_file, "Event Type\tDescription\tTimestamp\n");
    for (int i = 0; i < num_entries; i++) {
        fprintf(log_file, "%s\t%s\t%ld\n", log[i].event_type, log[i].description, log[i].timestamp);
    }

    fclose(log_file);
}

int main() {
    log_event("Program Start", "The program has started.");

    int choice;
    do {
        printf("\nChoose an option:\n");
        printf("1. Log an event\n");
        printf("2. Print log\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char event_type[50];
                char description[200];
                printf("Enter event type: ");
                scanf("%s", event_type);
                printf("Enter description: ");
                scanf("%s", description);
                log_event(event_type, description);
                printf("Event logged successfully.\n");
                break;
            case 2:
                print_log();
                break;
            case 3:
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}