//Falcon-180B DATASET v1.0 Category: System event logger ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LOG_ENTRIES 1000
#define LOG_FILE "system_log.txt"

typedef struct {
    time_t timestamp;
    char event[256];
} log_entry;

log_entry log[MAX_LOG_ENTRIES];
int current_log_entry = 0;

void log_event(char *event) {
    time_t now = time(NULL);
    strcpy(log[current_log_entry].event, event);
    log[current_log_entry].timestamp = now;
    current_log_entry = (current_log_entry + 1) % MAX_LOG_ENTRIES;
}

void print_log() {
    FILE *f = fopen(LOG_FILE, "w");
    if (!f) {
        printf("Error: could not open log file\n");
        exit(1);
    }
    for (int i = 0; i < MAX_LOG_ENTRIES; i++) {
        if (log[i].timestamp == 0) {
            continue;
        }
        fprintf(f, "%s: %s\n", ctime(&log[i].timestamp), log[i].event);
    }
    fclose(f);
}

int main() {
    log_event("System started");

    int choice;
    do {
        printf("Choose an action:\n");
        printf("1. Log an event\n");
        printf("2. Print log\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char event[256];
                printf("Enter event: ");
                scanf("%s", event);
                log_event(event);
                break;
            case 2:
                print_log();
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice\n");
        }
    } while (choice!= 3);

    return 0;
}