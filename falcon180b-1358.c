//Falcon-180B DATASET v1.0 Category: System event logger ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LOG_SIZE 1000
#define MAX_LOG_ENTRIES 10000
#define LOG_FILE "event_log.txt"

typedef struct {
    char event[100];
    time_t timestamp;
} log_entry;

log_entry log[MAX_LOG_ENTRIES];
int log_index = 0;

void log_event(char *event) {
    log_entry new_entry;
    strcpy(new_entry.event, event);
    new_entry.timestamp = time(NULL);

    if (log_index >= MAX_LOG_ENTRIES) {
        log_index = 0;
    }

    log[log_index] = new_entry;
    log_index++;
}

void save_log() {
    FILE *log_file;
    log_file = fopen(LOG_FILE, "w");

    if (log_file == NULL) {
        printf("Error: could not open log file.\n");
        exit(1);
    }

    for (int i = 0; i < log_index; i++) {
        fprintf(log_file, "%s - %ld\n", log[i].event, log[i].timestamp);
    }

    fclose(log_file);
}

void load_log() {
    FILE *log_file;
    log_file = fopen(LOG_FILE, "r");

    if (log_file == NULL) {
        printf("Error: could not open log file.\n");
        exit(1);
    }

    char event[100];
    while (fscanf(log_file, "%s - %ld\n", event, &log[log_index].timestamp)!= EOF) {
        strcpy(log[log_index].event, event);
        log_index++;
    }

    fclose(log_file);
}

int main() {
    srand(time(NULL));

    int choice;
    do {
        printf("1. Log event\n");
        printf("2. Save log\n");
        printf("3. Load log\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char event[100];
                printf("Enter event: ");
                scanf("%s", event);
                log_event(event);
                break;
            case 2:
                save_log();
                break;
            case 3:
                load_log();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    } while (1);

    return 0;
}