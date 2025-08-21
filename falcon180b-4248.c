//Falcon-180B DATASET v1.0 Category: System event logger ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define EVENT_BUFFER_SIZE 1024

typedef struct {
    char message[EVENT_BUFFER_SIZE];
    time_t timestamp;
} event_t;

event_t event_buffer[MAX_EVENTS];
int event_index = 0;

void log_event(char* message) {
    if (event_index >= MAX_EVENTS) {
        fprintf(stderr, "Event buffer full\n");
        return;
    }

    event_t* event = &event_buffer[event_index];
    strncpy(event->message, message, EVENT_BUFFER_SIZE - 1);
    event->message[EVENT_BUFFER_SIZE - 1] = '\0';
    event->timestamp = time(NULL);

    event_index++;
}

void print_event_log() {
    if (event_index == 0) {
        fprintf(stdout, "No events to display\n");
        return;
    }

    fprintf(stdout, "Event Log:\n");
    fprintf(stdout, "--------------------\n");

    for (int i = 0; i < event_index; i++) {
        event_t* event = &event_buffer[i];
        fprintf(stdout, "%s - %s\n", ctime(&event->timestamp), event->message);
    }
}

int main() {
    log_event("Program started");

    int choice;
    do {
        fprintf(stdout, "\nChoose an option:\n");
        fprintf(stdout, "1. Log an event\n");
        fprintf(stdout, "2. Display event log\n");
        fprintf(stdout, "3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char message[EVENT_BUFFER_SIZE];
                fprintf(stdout, "Enter event message: ");
                scanf("%s", message);
                log_event(message);
                break;
            case 2:
                print_event_log();
                break;
            case 3:
                fprintf(stdout, "Exiting program...\n");
                break;
            default:
                fprintf(stdout, "Invalid choice\n");
        }
    } while (choice!= 3);

    return 0;
}