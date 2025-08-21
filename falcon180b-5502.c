//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 1000
#define MAX_TIMESTAMPS 1000000

typedef struct {
    int id;
    time_t timestamp;
} Event;

typedef struct {
    Event events[MAX_EVENTS];
    int num_events;
} Timeline;

int compare_timestamps(const void *a, const void *b) {
    const time_t *timestamp_a = a;
    const time_t *timestamp_b = b;

    if (*timestamp_a < *timestamp_b) {
        return -1;
    } else if (*timestamp_a > *timestamp_b) {
        return 1;
    } else {
        return 0;
    }
}

void add_event(Timeline *timeline, int id, time_t timestamp) {
    if (timeline->num_events >= MAX_EVENTS) {
        printf("Error: Maximum number of events reached.\n");
        exit(1);
    }

    timeline->events[timeline->num_events].id = id;
    timeline->events[timeline->num_events].timestamp = timestamp;
    timeline->num_events++;
}

void print_timeline(Timeline *timeline) {
    qsort(timeline->events, timeline->num_events, sizeof(Event), compare_timestamps);

    for (int i = 0; i < timeline->num_events; i++) {
        printf("%d: %s\n", timeline->events[i].id, ctime(&timeline->events[i].timestamp));
    }
}

int main() {
    Timeline timeline;
    memset(&timeline, 0, sizeof(timeline));

    int choice;
    do {
        printf("\nTime Travel Simulator\n");
        printf("1. Add event\n");
        printf("2. Print timeline\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            int id;
            time_t timestamp;
            printf("Enter event ID: ");
            scanf("%d", &id);
            printf("Enter event timestamp (YYYY-MM-DD HH:MM:SS): ");
            scanf("%s", ctime(&timestamp));
            add_event(&timeline, id, timestamp);
            break;

        case 2:
            print_timeline(&timeline);
            break;

        case 3:
            exit(0);

        default:
            printf("Invalid choice.\n");
        }

    } while (1);

    return 0;
}