//Falcon-180B DATASET v1.0 Category: System event logger ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_LOG_SIZE 10000
#define MAX_LOG_ENTRIES 100

typedef struct log_entry {
    char message[512];
    time_t timestamp;
} log_entry_t;

log_entry_t log[MAX_LOG_ENTRIES];
int log_index = 0;

void write_log_entry(char* message) {
    strcpy(log[log_index].message, message);
    log[log_index].timestamp = time(NULL);
    log_index = (log_index + 1) % MAX_LOG_ENTRIES;
}

void print_log() {
    printf("\nLog:\n");
    for (int i = 0; i < MAX_LOG_ENTRIES; i++) {
        if (log[i].timestamp!= 0) {
            printf("%s - %s\n", ctime(&log[i].timestamp), log[i].message);
        }
    }
}

int main() {
    srand(time(NULL));
    printf("Welcome to the C System Event Logger Example Program!\n\n");

    int choice;
    while (1) {
        printf("\nWhat would you like to do?\n");
        printf("1. Log an event\n");
        printf("2. View the log\n");
        printf("3. Exit\n");
        printf("> ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char event[512];
                printf("\nEnter the event to log: ");
                scanf("%s", event);
                write_log_entry(event);
                printf("\nEvent logged successfully.\n");
                break;
            case 2:
                print_log();
                break;
            case 3:
                exit(0);
            default:
                printf("\nInvalid choice. Please try again.\n");
        }
    }

    return 0;
}