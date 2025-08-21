//Falcon-180B DATASET v1.0 Category: System event logger ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_ENTRIES 100
#define MAX_LOG_ENTRY_LENGTH 256

typedef struct {
    char message[MAX_LOG_ENTRY_LENGTH];
    time_t timestamp;
} LogEntry;

void add_log_entry(LogEntry* log, const char* message) {
    strncpy(log->message, message, MAX_LOG_ENTRY_LENGTH);
    log->timestamp = time(NULL);
}

void print_log(LogEntry log[], int num_entries) {
    for (int i = 0; i < num_entries; i++) {
        printf("%s (%ld)\n", log[i].message, log[i].timestamp);
    }
}

int main() {
    LogEntry log[MAX_LOG_ENTRIES];
    int num_entries = 0;

    add_log_entry(&log[num_entries], "Program started");
    num_entries++;

    int choice;
    do {
        printf("\nChoose an option:\n");
        printf("1. Add log entry\n");
        printf("2. Print log\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char message[MAX_LOG_ENTRY_LENGTH];
                printf("Enter log message: ");
                scanf("%s", message);
                add_log_entry(&log[num_entries], message);
                num_entries++;
                break;
            case 2:
                print_log(log, num_entries);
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