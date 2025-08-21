//Falcon-180B DATASET v1.0 Category: System event logger ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENT_SIZE 1000

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

void log_event(const char* event) {
    Event* new_event = (Event*)malloc(sizeof(Event));
    strncpy(new_event->event, event, MAX_EVENT_SIZE);
    new_event->timestamp = time(NULL);
    printf("Event logged: %s\n", new_event->event);
}

void print_log(FILE* log_file) {
    rewind(log_file);
    Event event;
    while (fread(&event, sizeof(Event), 1, log_file) == 1) {
        printf("%s - %s\n", ctime(&event.timestamp), event.event);
    }
}

int main() {
    FILE* log_file = fopen("event_log.txt", "a+");

    if (log_file == NULL) {
        printf("Error opening log file.\n");
        return 1;
    }

    log_event("Program started.");

    int choice;
    do {
        printf("\nChoose an option:\n");
        printf("1. Log event\n");
        printf("2. Print log\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char event[MAX_EVENT_SIZE];
                printf("Enter event: ");
                scanf("%s", event);
                log_event(event);
                break;
            case 2:
                print_log(log_file);
                break;
            case 3:
                printf("Exiting program...\n");
                fclose(log_file);
                return 0;
            default:
                printf("Invalid choice.\n");
        }

    } while (choice!= 3);

    return 0;
}