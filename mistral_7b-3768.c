//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100

typedef struct {
    int id;
    char description[100];
    time_t timestamp;
} Event;

Event events[MAX_EVENTS];
int event_count = 0;

void log_event(int id, const char *description) {
    if (event_count >= MAX_EVENTS) {
        printf("Event log is full!\n");
        return;
    }

    time_t now = time(NULL);
    struct tm *tm = localtime(&now);

    strcpy(events[event_count].description, description);
    events[event_count].id = id;
    events[event_count].timestamp = now;

    printf("\nEvent logged:\n");
    printf("ID: %d\n", id);
    printf("Description: %s\n", events[event_count].description);
    printf("Timestamp: %s", asctime(tm));

    event_count++;
}

int main() {
    log_event(1, "Program started");
    log_event(2, "Variable assigned: x = 5");
    log_event(3, "Function called: square(x)");

    for (int i = 0; i < event_count; i++) {
        printf("\nEvent %d:\n", i + 1);
        printf("ID: %d\n", events[i].id);
        printf("Description: %s\n", events[i].description);
        printf("Timestamp: %s", ctime(&events[i].timestamp));
    }

    return 0;
}