//Falcon-180B DATASET v1.0 Category: System event logger ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENT_SIZE 1000
#define EVENT_FILE "event.log"

typedef struct {
    char message[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

void log_event(const char* message) {
    Event event;
    strncpy(event.message, message, MAX_EVENT_SIZE - 1);
    event.message[MAX_EVENT_SIZE - 1] = '\0';
    time(&event.timestamp);

    FILE* file = fopen(EVENT_FILE, "a");
    if (file == NULL) {
        printf("Error: Failed to open event log file.\n");
        return;
    }

    fprintf(file, "%s - %ld\n", event.message, event.timestamp);
    fclose(file);
}

int main() {
    log_event("Program started");

    int choice;
    do {
        printf("\nEvent Logger Menu:\n");
        printf("1. Log an event\n");
        printf("2. View event log\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char message[MAX_EVENT_SIZE];
                printf("Enter your message (maximum %d characters): ", MAX_EVENT_SIZE - 1);
                scanf("%s", message);
                log_event(message);
                break;
            case 2:
                system("cat " EVENT_FILE);
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice!= 3);

    return 0;
}