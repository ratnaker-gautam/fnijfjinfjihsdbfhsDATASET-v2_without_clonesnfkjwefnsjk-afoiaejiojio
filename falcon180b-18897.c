//Falcon-180B DATASET v1.0 Category: System event logger ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_EVENT_SIZE 1024

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

Event events[MAX_EVENTS];
int num_events = 0;

void log_event(const char* event) {
    struct tm tm = {0};
    time_t now = time(NULL);
    localtime_r(&now, &tm);
    strftime(event+strlen(event), MAX_EVENT_SIZE-strlen(event), " %Y-%m-%d %H:%M:%S", &tm);
    events[num_events++] = (Event){.event = event,.timestamp = now};
    if (num_events == MAX_EVENTS) {
        num_events = 0;
    }
}

void print_events() {
    for (int i = 0; i < num_events; i++) {
        printf("%s\n", events[i].event);
    }
}

int main() {
    srand(time(NULL));

    int num_random_events = rand() % 10 + 1;
    for (int i = 0; i < num_random_events; i++) {
        char event[MAX_EVENT_SIZE];
        sprintf(event, "Random event %d", i+1);
        log_event(event);
    }

    int num_user_events = 0;
    char input[MAX_EVENT_SIZE];
    while (fgets(input, MAX_EVENT_SIZE, stdin)!= NULL) {
        if (num_user_events == MAX_EVENTS - num_random_events) {
            printf("Maximum number of events reached.\n");
            break;
        }
        log_event(input);
        num_user_events++;
    }

    print_events();

    return 0;
}