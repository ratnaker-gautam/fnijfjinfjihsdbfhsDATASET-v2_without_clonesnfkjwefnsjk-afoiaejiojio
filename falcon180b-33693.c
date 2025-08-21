//Falcon-180B DATASET v1.0 Category: System event logger ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENT_SIZE 1000

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

void log_event(const char* event) {
    Event e;
    strncpy(e.event, event, MAX_EVENT_SIZE);
    e.timestamp = time(NULL);

    FILE* log_file = fopen("event_log.txt", "a");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        return;
    }

    fprintf(log_file, "%s - %s\n", ctime(&e.timestamp), e.event);
    fclose(log_file);
}

int main() {
    log_event("Program started.");

    int choice;
    while (1) {
        printf("\nChoose an option:\n");
        printf("1. Log an event\n");
        printf("2. View log\n");
        printf("3. Exit\n");

        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char event[MAX_EVENT_SIZE];
                printf("Enter event to log: ");
                scanf("%s", event);
                log_event(event);
                break;
            case 2:
                printf("Log:\n");
                FILE* log_file = fopen("event_log.txt", "r");
                if (log_file == NULL) {
                    printf("Log file is empty.\n");
                } else {
                    char line[MAX_EVENT_SIZE];
                    while (fgets(line, MAX_EVENT_SIZE, log_file)!= NULL) {
                        printf("%s", line);
                    }
                    fclose(log_file);
                }
                break;
            case 3:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid option.\n");
        }
    }

    return 0;
}