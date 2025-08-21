//Falcon-180B DATASET v1.0 Category: System event logger ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_EVENT_SIZE 1024
#define MAX_EVENTS 1000
#define EVENT_FILE "event.log"

typedef struct {
    char message[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

int event_count = 0;
Event events[MAX_EVENTS];

void log_event(const char* message) {
    if (event_count >= MAX_EVENTS) {
        fprintf(stderr, "Event buffer full\n");
        return;
    }

    time_t now = time(NULL);
    strncpy(events[event_count].message, message, MAX_EVENT_SIZE);
    events[event_count].timestamp = now;
    event_count++;
}

void write_events_to_file() {
    FILE* file = fopen(EVENT_FILE, "w");
    if (file == NULL) {
        fprintf(stderr, "Failed to open event file for writing\n");
        return;
    }

    for (int i = 0; i < event_count; i++) {
        fprintf(file, "%s %ld\n", events[i].message, events[i].timestamp);
    }

    fclose(file);
}

void read_events_from_file() {
    struct stat file_stat;
    if (stat(EVENT_FILE, &file_stat) == -1) {
        fprintf(stderr, "Event file not found\n");
        return;
    }

    FILE* file = fopen(EVENT_FILE, "r");
    if (file == NULL) {
        fprintf(stderr, "Failed to open event file for reading\n");
        return;
    }

    Event event;
    while (fscanf(file, "%s %ld", event.message, &event.timestamp) == 2) {
        printf("%s %ld\n", event.message, event.timestamp);
    }

    fclose(file);
}

int main() {
    log_event("Program started");

    int choice;
    do {
        printf("1. Log event\n");
        printf("2. Write events to file\n");
        printf("3. Read events from file\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char message[MAX_EVENT_SIZE];
                printf("Enter event message: ");
                scanf("%s", message);
                log_event(message);
                break;
            case 2:
                write_events_to_file();
                break;
            case 3:
                read_events_from_file();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    } while (choice!= 4);

    return 0;
}