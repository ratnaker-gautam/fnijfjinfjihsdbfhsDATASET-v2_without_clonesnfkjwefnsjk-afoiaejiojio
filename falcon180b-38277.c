//Falcon-180B DATASET v1.0 Category: System event logger ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_EVENTS 100
#define EVENT_FILE "events.log"

typedef struct {
    char type[20];
    char message[100];
    time_t timestamp;
} Event;

int event_count = 0;
Event events[MAX_EVENTS];

void log_event(char* type, char* message) {
    if (event_count >= MAX_EVENTS) {
        printf("Event buffer full.\n");
        return;
    }

    strcpy(events[event_count].type, type);
    strcpy(events[event_count].message, message);
    events[event_count].timestamp = time(NULL);

    event_count++;
}

void write_events_to_file() {
    FILE* file = fopen(EVENT_FILE, "w");

    if (file == NULL) {
        printf("Failed to open event file.\n");
        return;
    }

    for (int i = 0; i < event_count; i++) {
        fprintf(file, "%s - %s - %ld\n", events[i].type, events[i].message, events[i].timestamp);
    }

    fclose(file);
}

int main() {
    printf("Event Logger started.\n");

    while (1) {
        char buffer[100];
        fgets(buffer, 100, stdin);

        if (strcmp(buffer, "exit\n") == 0) {
            write_events_to_file();
            printf("Event Logger stopped.\n");
            break;
        }

        char* type = strtok(buffer, " ");
        char* message = strtok(NULL, "\n");

        if (type == NULL || message == NULL) {
            printf("Invalid event format.\n");
            continue;
        }

        log_event(type, message);
    }

    return 0;
}