//Falcon-180B DATASET v1.0 Category: System event logger ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 100
#define EVENT_LOG_FILE "event_log.txt"

typedef struct {
    time_t timestamp;
    char event[100];
} Event;

void log_event(char* event_str) {
    FILE* log_file = fopen(EVENT_LOG_FILE, "a");
    if (log_file == NULL) {
        printf("Could not open event log file.\n");
        return;
    }

    Event event = {time(NULL), event_str};
    fwrite(&event, sizeof(Event), 1, log_file);

    fclose(log_file);
}

int main() {
    int num_events = 0;
    Event events[MAX_EVENTS];

    while (1) {
        char input_buffer[100];
        printf("Enter an event (or type 'quit' to exit): ");
        fgets(input_buffer, sizeof(input_buffer), stdin);
        input_buffer[strcspn(input_buffer, "\n")] = '\0';

        if (strcmp(input_buffer, "quit") == 0) {
            break;
        }

        if (num_events >= MAX_EVENTS) {
            printf("Event buffer is full.\n");
            continue;
        }

        log_event(input_buffer);
        strcpy(events[num_events].event, input_buffer);
        num_events++;
    }

    rewind(stdin);

    printf("Event log:\n");
    for (int i = 0; i < num_events; i++) {
        printf("%s - %s\n", ctime(&events[i].timestamp), events[i].event);
    }

    return 0;
}