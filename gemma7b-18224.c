//Gemma-7B DATASET v1.0 Category: System event logger ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>

#define MAX_EVENTS 1024

typedef struct EventLog {
    char timestamp[20];
    char event_name[256];
    int event_data;
    struct EventLog* next;
} EventLog;

EventLog* head = NULL;

void log_event(char* name, int data) {
    EventLog* new_event = malloc(sizeof(EventLog));
    time_t t = time(NULL);
    strftime(new_event->timestamp, 20, "%Y-%m-%d %H:%M:%S", localtime(&t));
    strcpy(new_event->event_name, name);
    new_event->event_data = data;
    new_event->next = NULL;

    if (head == NULL) {
        head = new_event;
    } else {
        EventLog* current = head;
        while (current->next) {
            current = current->next;
        }
        current->next = new_event;
    }
}

int main() {
    log_event("System boot", 0);
    log_event("User login", 123);
    log_event("File download", 500);
    log_event("Game start", 1000);

    EventLog* current = head;
    while (current) {
        printf("Timestamp: %s\n", current->timestamp);
        printf("Event name: %s\n", current->event_name);
        printf("Event data: %d\n", current->event_data);
        printf("\n");
        current = current->next;
    }

    return 0;
}