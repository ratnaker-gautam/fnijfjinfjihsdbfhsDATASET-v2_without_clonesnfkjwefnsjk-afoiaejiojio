//Falcon-180B DATASET v1.0 Category: System event logger ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LENGTH 1024

typedef struct {
    time_t timestamp;
    char message[MAX_EVENT_LENGTH];
} Event;

void log_event(const char* message) {
    Event event;
    time(&event.timestamp);
    strncpy(event.message, message, MAX_EVENT_LENGTH);
    event.message[MAX_EVENT_LENGTH - 1] = '\0';

    FILE* log_file = fopen("event_log.txt", "a");
    if (log_file == NULL) {
        printf("Error: could not open log file.\n");
        return;
    }

    fprintf(log_file, "%s\n", ctime(&event.timestamp));
    fprintf(log_file, "Message: %s\n\n", event.message);

    fclose(log_file);
}

int main() {
    setbuf(stdout, NULL);

    int num_events = 0;
    Event events[MAX_EVENTS];

    while (num_events < MAX_EVENTS) {
        char input[MAX_EVENT_LENGTH];
        printf("Enter an event message (or press enter to stop):\n");
        fgets(input, MAX_EVENT_LENGTH, stdin);

        if (strcmp(input, "\n") == 0) {
            break;
        }

        log_event(input);
        strncpy(events[num_events].message, input, MAX_EVENT_LENGTH);
        events[num_events].message[MAX_EVENT_LENGTH - 1] = '\0';
        events[num_events++].timestamp = time(NULL);
    }

    printf("\nEvent log:\n");
    for (int i = 0; i < num_events; i++) {
        printf("%s\n", ctime(&events[i].timestamp));
        printf("Message: %s\n\n", events[i].message);
    }

    return 0;
}