//Falcon-180B DATASET v1.0 Category: System event logger ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_EVENT_SIZE 100
#define MAX_EVENT_NUM 1000

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
    int event_id;
} event_t;

event_t events[MAX_EVENT_NUM];
int event_count = 0;

void add_event(char *event_str, int event_id) {
    strncpy(events[event_count].event, event_str, MAX_EVENT_SIZE);
    events[event_count].event_id = event_id;
    events[event_count].timestamp = time(NULL);
    event_count++;
}

void print_events() {
    printf("Event Log:\n");
    for (int i = 0; i < event_count; i++) {
        printf("%d: %s - %ld\n", events[i].event_id, events[i].event, events[i].timestamp);
    }
}

int main() {
    srand(time(NULL));

    int num_events = rand() % MAX_EVENT_NUM + 1;
    printf("Generating %d random events...\n", num_events);

    for (int i = 0; i < num_events; i++) {
        int event_type = rand() % 5;
        switch (event_type) {
            case 0:
                add_event("Login attempt", i+1);
                break;
            case 1:
                add_event("File created", i+1);
                break;
            case 2:
                add_event("File deleted", i+1);
                break;
            case 3:
                add_event("System restart", i+1);
                break;
            case 4:
                add_event("Error occurred", i+1);
                break;
        }
    }

    print_events();

    return 0;
}