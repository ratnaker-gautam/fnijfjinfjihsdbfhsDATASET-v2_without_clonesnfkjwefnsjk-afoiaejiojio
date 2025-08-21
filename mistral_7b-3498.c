//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_EVENTS 100
#define EVENT_SIZE 256

typedef struct {
    char timestamp[19];
    char message[EVENT_SIZE];
} Event;

Event events[MAX_EVENTS];
int head = 0, tail = 0;

void log_event(const char *message) {
    if (tail == MAX_EVENTS) {
        printf("Event log is full.\n");
        return;
    }

    time_t now;
    struct tm *tm;

    time(&now);
    tm = localtime(&now);

    strftime(events[tail].timestamp, sizeof(events[tail].timestamp), "%Y-%m-%d %H:%M:%S", tm);

    strncpy(events[tail].message, message, EVENT_SIZE - 1);

    tail++;
    if (tail >= MAX_EVENTS) tail = 0;
}

int main() {
    int i;

    puts("Satisfied Event Logger v1.0\n");

    while (1) {
        sleep(1); // Log an event every second

        log_event("System is running smoothly.\n");

        for (i = head; i != tail; i = (i + 1) % MAX_EVENTS) {
            printf("%s %s\n", events[i].timestamp, events[i].message);
        }
    }

    return EXIT_SUCCESS;
}