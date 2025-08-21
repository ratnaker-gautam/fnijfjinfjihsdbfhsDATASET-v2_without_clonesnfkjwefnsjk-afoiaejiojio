//Falcon-180B DATASET v1.0 Category: System event logger ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 1000
#define MAX_EVENT_LENGTH 256

typedef struct {
    char message[MAX_EVENT_LENGTH];
    time_t timestamp;
} Event;

void log_event(const char* message) {
    time_t now = time(NULL);
    struct tm* tm = localtime(&now);

    char timestamp_str[32];
    strftime(timestamp_str, sizeof(timestamp_str), "%Y-%m-%d %H:%M:%S", tm);

    printf("%s - %s\n", timestamp_str, message);
}

int main() {
    Event events[MAX_EVENTS];
    int event_count = 0;

    while (1) {
        char input[MAX_EVENT_LENGTH];
        printf("Enter an event (or leave blank to exit): ");
        fgets(input, sizeof(input), stdin);

        if (input[0] == '\0') {
            break;
        }

        strcpy(events[event_count].message, input);
        events[event_count].timestamp = time(NULL);
        event_count++;

        if (event_count >= MAX_EVENTS) {
            printf("Event buffer full, exiting.\n");
            break;
        }
    }

    printf("\nEvent log:\n");
    for (int i = 0; i < event_count; i++) {
        log_event(events[i].message);
    }

    return 0;
}