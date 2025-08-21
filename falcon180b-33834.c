//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LENGTH 80

typedef struct {
    time_t time;
    char message[MAX_EVENT_LENGTH];
} event_t;

event_t events[MAX_EVENTS];
int num_events = 0;

void add_event(time_t time, char* message) {
    if (num_events >= MAX_EVENTS) {
        printf("Error: Too many events.\n");
        return;
    }
    events[num_events] = (event_t) {
       .time = time,
       .message = message
    };
    num_events++;
}

int main() {
    srand(time(NULL));

    add_event(946684800, "Construction of the Great Castle begins.");
    add_event(949709600, "The Great Castle is completed.");
    add_event(954316800, "The King's coronation takes place.");
    add_event(958922400, "The first jousting tournament is held.");
    add_event(963528000, "The Black Plague ravages the kingdom.");
    add_event(968133600, "The first printing press arrives in the kingdom.");
    add_event(972739200, "The Renaissance begins in the kingdom.");
    add_event(976345600, "The first play is performed in the Great Castle.");
    add_event(980952000, "The kingdom discovers the New World.");
    add_event(985558400, "The Industrial Revolution begins in the kingdom.");

    int current_time = 946684800;

    while (1) {
        printf("Current time: %s\n", ctime(&current_time));

        int i;
        for (i = 0; i < num_events; i++) {
            if (events[i].time > current_time) {
                break;
            }
            printf("%s\n", events[i].message);
        }

        if (i == num_events) {
            printf("No more events.\n");
            break;
        }

        current_time += rand() % (3600 * 24 * 365);
    }

    return 0;
}