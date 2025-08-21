//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 1000

typedef struct {
    time_t time;
    char *description;
} Event;

int num_events = 0;
Event events[MAX_EVENTS];

void add_event(time_t time, char *description) {
    if (num_events >= MAX_EVENTS) {
        printf("Error: Too many events.\n");
        return;
    }
    events[num_events].time = time;
    events[num_events].description = strdup(description);
    num_events++;
}

int compare_events(const void *a, const void *b) {
    Event *event_a = (Event *)a;
    Event *event_b = (Event *)b;
    if (event_a->time < event_b->time) {
        return -1;
    } else if (event_a->time > event_b->time) {
        return 1;
    } else {
        return 0;
    }
}

void print_events() {
    qsort(events, num_events, sizeof(Event), compare_events);
    for (int i = 0; i < num_events; i++) {
        printf("%s at %s\n", events[i].description, ctime(&events[i].time));
    }
}

int main() {
    srand(time(NULL));
    int choice;
    do {
        printf("1. Add event\n2. Print events\n3. Time travel\n4. Quit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                time_t time;
                char description[100];
                printf("Enter time (YYYY-MM-DD HH:MM:SS): ");
                scanf("%s", description);
                time = mktime(description);
                printf("Enter event description: ");
                scanf("%s", description);
                add_event(time, description);
                break;
            case 2:
                print_events();
                break;
            case 3:
                time_t target_time;
                printf("Enter target time (YYYY-MM-DD HH:MM:SS): ");
                scanf("%s", description);
                target_time = mktime(description);
                for (int i = 0; i < num_events; i++) {
                    if (events[i].time > target_time) {
                        printf("%s at %s\n", events[i].description, ctime(&events[i].time));
                    }
                }
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 4);
    return 0;
}