//Falcon-180B DATASET v1.0 Category: System event logger ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LOG_SIZE 100
#define MAX_LOG_ENTRIES 50
#define LOG_FILE_NAME "event.log"

typedef struct log_entry {
    char message[100];
    time_t timestamp;
} log_entry_t;

log_entry_t log_entries[MAX_LOG_ENTRIES];
int log_size = 0;

void log_event(char *message) {
    time_t now = time(NULL);
    if (log_size >= MAX_LOG_SIZE) {
        log_size = 0;
    }
    strncpy(log_entries[log_size].message, message, 100);
    log_entries[log_size].timestamp = now;
    log_size++;
}

void write_to_file() {
    FILE *log_file;
    log_file = fopen(LOG_FILE_NAME, "w");
    if (log_file == NULL) {
        printf("Error: Failed to open log file.\n");
        exit(1);
    }
    fprintf(log_file, "Timestamp\tMessage\n");
    for (int i = 0; i < log_size; i++) {
        fprintf(log_file, "%ld\t%s\n", log_entries[i].timestamp, log_entries[i].message);
    }
    fclose(log_file);
}

int main() {
    printf("Event Logger Example Program\n");
    log_event("Program started.");

    int option;
    while (1) {
        printf("\nEnter an option:\n");
        printf("1. Log event\n");
        printf("2. View log\n");
        printf("3. Exit\n");
        scanf("%d", &option);

        switch (option) {
            case 1:
                printf("Enter message: ");
                char message[100];
                scanf("%s", message);
                log_event(message);
                break;
            case 2:
                write_to_file();
                break;
            case 3:
                printf("Exiting program.\n");
                exit(0);
            default:
                printf("Invalid option.\n");
        }
    }

    return 0;
}