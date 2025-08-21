//Falcon-180B DATASET v1.0 Category: System event logger ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <unistd.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LENGTH 100

typedef struct {
    char event[MAX_EVENT_LENGTH];
    time_t timestamp;
} Event;

Event events[MAX_EVENTS];
int num_events = 0;

void log_event(char* event) {
    if (num_events >= MAX_EVENTS) {
        printf("Event buffer full, dropping event: %s\n", event);
        return;
    }
    strncpy(events[num_events].event, event, MAX_EVENT_LENGTH);
    events[num_events].timestamp = time(NULL);
    num_events++;
}

void print_events() {
    printf("--------------------EVENT LOG--------------------\n");
    for (int i = 0; i < num_events; i++) {
        printf("%s - %s\n", ctime(&events[i].timestamp), events[i].event);
    }
    printf("-------------------------------------------------\n");
}

int main() {
    setvbuf(stdout, NULL, _IONBF, 0);
    printf("Starting event logger...\n");
    while (1) {
        char input[MAX_EVENT_LENGTH];
        printf("Enter event: ");
        fgets(input, MAX_EVENT_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';
        log_event(input);
        if (num_events >= MAX_EVENTS) {
            print_events();
            num_events = 0;
        }
    }
    return 0;
}