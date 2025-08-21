//Falcon-180B DATASET v1.0 Category: System event logger ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 1000
#define MAX_EVENT_SIZE 512

typedef struct {
    char message[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

void log_event(const char* message) {
    time_t now = time(NULL);
    struct tm* tm = localtime(&now);
    char timestamp_str[32];
    strftime(timestamp_str, sizeof(timestamp_str), "%Y-%m-%d %H:%M:%S", tm);

    printf("Event logged at %s: %s\n", timestamp_str, message);
}

int main() {
    Event events[MAX_EVENTS];
    int event_count = 0;

    while (1) {
        char input[MAX_EVENT_SIZE];
        printf("Enter an event to log (or leave blank to exit):\n");
        fgets(input, sizeof(input), stdin);

        if (strlen(input) == 0) {
            break;
        }

        strncpy(events[event_count].message, input, MAX_EVENT_SIZE - 1);
        events[event_count].message[MAX_EVENT_SIZE - 1] = '\0';
        events[event_count].timestamp = time(NULL);
        event_count++;

        if (event_count >= MAX_EVENTS) {
            printf("Event buffer full, oldest event will be overwritten.\n");
            event_count = MAX_EVENTS - 1;
        }
    }

    printf("\nEvent log:\n");
    for (int i = 0; i < event_count; i++) {
        printf("Timestamp: %s\nMessage: %s\n", ctime(&events[i].timestamp), events[i].message);
    }

    return 0;
}