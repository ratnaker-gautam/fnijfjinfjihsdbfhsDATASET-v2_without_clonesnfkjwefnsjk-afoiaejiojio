//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define EVENT_SIZE 256

typedef struct {
    char timestamp[20];
    char event[EVENT_SIZE];
} EventLog;

EventLog event_log[MAX_EVENTS];
int log_index = 0;

void log_event(const char *event) {
    time_t now;
    struct tm *tm;
    char timestamp[20];

    time(&now);
    tm = localtime(&now);

    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", tm);

    strcpy(event_log[log_index].timestamp, timestamp);
    strcpy(event_log[log_index].event, event);
    log_index = (log_index + 1) % MAX_EVENTS;

    printf("[%s] %s\n", timestamp, event);
}

int main() {
    char input[EVENT_SIZE];

    while (1) {
        printf("Enter an event (or type 'quit' to exit): ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "quit") == 0) {
            break;
        }

        log_event(input);
    }

    return 0;
}