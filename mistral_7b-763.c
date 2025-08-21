//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 50
#define EVENT_SIZE 256

struct event {
    char timestamp[32];
    char description[EVENT_SIZE];
};

struct event log[MAX_EVENTS];
int log_index = 0;

void log_event(char *description) {
    time_t now;
    struct tm *local;
    strftime(log[log_index].timestamp, sizeof(log[log_index].timestamp), "%Y-%m-%d %H:%M:%S", localtime_r(&now, &local));
    strcpy(log[log_index].description, description);
    log_index++;
    if (log_index == MAX_EVENTS) {
        printf("Event log is full, discarding event: %s\n", description);
    }
}

int main() {
    char event_description[EVENT_SIZE];

    while (1) {
        printf("Enter event description or type 'exit' to quit: ");
        fgets(event_description, sizeof(event_description), stdin);
        event_description[strcspn(event_description, "\n")] = '\0'; // Remove newline character

        if (strcmp(event_description, "exit") == 0) {
            break;
        }

        log_event(event_description);
        printf("Event logged: %s\n", log[log_index - 1].timestamp);
    }

    printf("\nPrinting event log:\n");
    for (int i = 0; i < log_index; i++) {
        printf("[%s] %s\n", log[i].timestamp, log[i].description);
    }

    return 0;
}