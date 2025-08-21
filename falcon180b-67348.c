//Falcon-180B DATASET v1.0 Category: System event logger ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LOG_SIZE 1000
#define LOG_FILE "event_log.txt"

typedef struct {
    char event[100];
    time_t timestamp;
} log_entry;

FILE* log_file;
int log_index = 0;

void init_logger() {
    log_file = fopen(LOG_FILE, "w");
    if (log_file == NULL) {
        printf("Error: Could not create log file.\n");
        exit(1);
    }
}

void log_event(char* event) {
    log_entry entry;
    strcpy(entry.event, event);
    entry.timestamp = time(NULL);

    if (log_index >= MAX_LOG_SIZE) {
        fclose(log_file);
        log_file = fopen(LOG_FILE, "w");
        log_index = 0;
    }

    fprintf(log_file, "%s - %s\n", ctime(&entry.timestamp), entry.event);
    log_index++;
}

void print_log() {
    char buffer[1024];
    rewind(log_file);

    while (fgets(buffer, sizeof(buffer), log_file)!= NULL) {
        printf("%s", buffer);
    }
}

int main() {
    init_logger();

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
                char event[100];
                printf("Enter event: ");
                scanf("%s", event);
                log_event(event);
                break;
            case 2:
                print_log();
                break;
            case 3:
                fclose(log_file);
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}