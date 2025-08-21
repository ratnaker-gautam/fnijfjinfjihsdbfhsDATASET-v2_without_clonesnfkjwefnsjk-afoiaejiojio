//Falcon-180B DATASET v1.0 Category: System event logger ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_ENTRIES 1000
#define LOG_ENTRY_SIZE 512

typedef struct {
    time_t timestamp;
    char message[LOG_ENTRY_SIZE];
} LogEntry;

LogEntry log[MAX_LOG_ENTRIES];
int num_entries = 0;

void log_message(const char* message) {
    time_t now = time(NULL);
    strncpy(log[num_entries].message, message, LOG_ENTRY_SIZE - 1);
    log[num_entries].message[LOG_ENTRY_SIZE - 1] = '\0';
    log[num_entries].timestamp = now;
    num_entries++;
    if (num_entries >= MAX_LOG_ENTRIES) {
        num_entries = 0;
    }
}

void print_log() {
    printf("Timestamp\tMessage\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%ld\t%s\n", log[i].timestamp, log[i].message);
    }
}

int main() {
    srand(time(NULL));

    log_message("Program started");

    int choice;
    do {
        printf("Choose an option:\n");
        printf("1. Log a message\n");
        printf("2. Print log\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                log_message("Hello, world!");
                break;
            case 2:
                print_log();
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    } while (1);

    return 0;
}