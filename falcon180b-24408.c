//Falcon-180B DATASET v1.0 Category: System event logger ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LOG_ENTRIES 1000

typedef struct log_entry {
    char message[1024];
    time_t timestamp;
} log_entry_t;

log_entry_t log_entries[MAX_LOG_ENTRIES];
int num_entries = 0;

void log_message(char* message) {
    if (num_entries >= MAX_LOG_ENTRIES) {
        printf("Log is full, cannot add more entries.\n");
        return;
    }

    strncpy(log_entries[num_entries].message, message, 1024);
    time(&log_entries[num_entries].timestamp);
    num_entries++;
}

void print_log() {
    printf("Log:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s - %s\n", ctime(&log_entries[i].timestamp), log_entries[i].message);
    }
}

int main() {
    log_message("Program started");

    int choice;
    while (1) {
        printf("\n1. Add log entry\n2. Print log\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char message[1024];
                printf("Enter log message: ");
                scanf("%s", message);
                log_message(message);
                break;
            case 2:
                print_log();
                break;
            case 3:
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}