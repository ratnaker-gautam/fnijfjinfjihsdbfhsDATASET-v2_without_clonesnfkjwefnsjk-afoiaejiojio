//Falcon-180B DATASET v1.0 Category: System event logger ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 1000
#define MAX_EVENT_NAME_LENGTH 50

typedef struct {
    char name[MAX_EVENT_NAME_LENGTH];
    int count;
    time_t first_occurrence;
    time_t last_occurrence;
} Event;

Event events[MAX_EVENTS];
int num_events = 0;

void log_event(char* name) {
    time_t now = time(NULL);
    if(num_events == MAX_EVENTS) {
        printf("Error: Maximum number of events reached.\n");
        return;
    }
    for(int i = 0; i < num_events; i++) {
        if(strcmp(events[i].name, name) == 0) {
            events[i].count++;
            events[i].last_occurrence = now;
            return;
        }
    }
    strncpy(events[num_events].name, name, MAX_EVENT_NAME_LENGTH);
    events[num_events].count = 1;
    events[num_events].first_occurrence = now;
    events[num_events].last_occurrence = now;
    num_events++;
}

void print_event_stats() {
    printf("Event\tCount\tFirst Occurrence\tLast Occurrence\n");
    for(int i = 0; i < num_events; i++) {
        printf("%s\t%d\t%s\t%s\n", events[i].name, events[i].count, ctime(&events[i].first_occurrence), ctime(&events[i].last_occurrence));
    }
}

int main() {
    srand(time(NULL));
    for(int i = 0; i < 10; i++) {
        char event_name[MAX_EVENT_NAME_LENGTH];
        sprintf(event_name, "Event %d", i);
        log_event(event_name);
        sleep(rand() % 5);
    }
    print_event_stats();
    return 0;
}