//Falcon-180B DATASET v1.0 Category: System event logger ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define LOG_FILE "event_log.txt"
#define MAX_LINE_LENGTH 1024
#define MAX_EVENT_LENGTH 256

typedef struct {
    char event[MAX_EVENT_LENGTH];
    time_t timestamp;
} Event;

void log_event(const char* event) {
    Event e;
    strncpy(e.event, event, MAX_EVENT_LENGTH);
    e.timestamp = time(NULL);
    FILE* log_file = fopen(LOG_FILE, "a");
    if (log_file!= NULL) {
        fprintf(log_file, "%s\t%ld\n", e.event, e.timestamp);
        fclose(log_file);
    }
}

int main() {
    setbuf(stdout, NULL);
    log_event("Program started");

    int choice;
    do {
        printf("\n");
        printf("1. Log an event\n");
        printf("2. View log\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char event[MAX_LINE_LENGTH];
                printf("Enter the event: ");
                scanf("%s", event);
                log_event(event);
                break;
            case 2:
                FILE* log_file = fopen(LOG_FILE, "r");
                if (log_file!= NULL) {
                    char line[MAX_LINE_LENGTH];
                    while (fgets(line, MAX_LINE_LENGTH, log_file)!= NULL) {
                        printf("%s", line);
                    }
                    fclose(log_file);
                } else {
                    printf("Log file not found.\n");
                }
                break;
            case 3:
                log_event("Program exited");
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}