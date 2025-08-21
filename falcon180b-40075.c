//Falcon-180B DATASET v1.0 Category: System event logger ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_ENTRIES 1000

typedef struct {
    time_t timestamp;
    char message[256];
} log_entry_t;

log_entry_t log_entries[MAX_LOG_ENTRIES];
int num_entries = 0;

void log_message(char* message) {
    time_t current_time = time(NULL);
    strcpy(log_entries[num_entries].message, message);
    log_entries[num_entries].timestamp = current_time;
    num_entries++;

    if (num_entries >= MAX_LOG_ENTRIES) {
        num_entries = 0;
    }
}

void print_log() {
    for (int i = 0; i < num_entries; i++) {
        printf("%s - %s\n", ctime(&log_entries[i].timestamp), log_entries[i].message);
    }
}

int main() {
    log_message("Program started");

    int choice;
    do {
        printf("\nEnter your choice:\n");
        printf("1. Add log entry\n");
        printf("2. Print log\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter log message: ");
                char message[256];
                scanf("%s", message);
                log_message(message);
                break;
            case 2:
                print_log();
                break;
            case 3:
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice\n");
        }
    } while (choice!= 3);

    return 0;
}