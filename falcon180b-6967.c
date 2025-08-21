//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_EVENTS 1000
#define MAX_TIME 1000000000

typedef struct {
    int type;
    int id;
    int time;
} Event;

int eventCount = 0;
Event events[MAX_EVENTS];

void addEvent(int type, int id, int time) {
    events[eventCount] = (Event) {type, id, time};
    eventCount++;
}

void travelBackInTime(int time) {
    printf("Traveling back in time to %d...\n", time);
    srand(time);
    for (int i = 0; i < eventCount; i++) {
        Event e = events[i];
        if (e.time > time) {
            e.time -= time;
            events[i] = e;
        }
    }
    eventCount = 0;
    printf("Arrived at %d.\n", time);
}

void travelForwardInTime(int time) {
    printf("Traveling forward in time to %d...\n", time);
    for (int i = 0; i < eventCount; i++) {
        Event e = events[i];
        if (e.time <= time) {
            events[i] = (Event) {e.type, e.id, time + rand() % 1000000};
        }
    }
    eventCount = 0;
    printf("Arrived at %d.\n", time);
}

int main() {
    srand(time(NULL));
    addEvent(0, 1, 1000);
    addEvent(1, 2, 2000);
    addEvent(0, 3, 3000);
    addEvent(1, 4, 4000);
    addEvent(0, 5, 5000);
    addEvent(1, 6, 6000);
    addEvent(0, 7, 7000);
    addEvent(1, 8, 8000);
    addEvent(0, 9, 9000);

    travelBackInTime(5000);
    travelForwardInTime(7000);

    return 0;
}