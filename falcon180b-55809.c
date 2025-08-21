//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define MAX_EVENTS 1000
#define MAX_TIME 10000000

typedef struct {
    int time;
    char *description;
} Event;

int main() {
    srand(time(NULL));

    Event events[MAX_EVENTS];
    int num_events = 0;

    int current_time = 0;
    int user_time = 0;

    while (num_events < MAX_EVENTS) {
        int event_time = rand() % MAX_TIME;
        if (event_time > current_time) {
            events[num_events].time = event_time;
            events[num_events].description = (char *)malloc(50 * sizeof(char));
            sprintf(events[num_events].description, "Event %d occurred at time %d", num_events + 1, event_time);
            num_events++;
        }
    }

    printf("Welcome to the Time Travel Simulator!\n");
    printf("You can travel back in time by entering a negative number or\n");
    printf("travel forward in time by entering a positive number.\n");

    while (1) {
        printf("Current time: %d\n", current_time);
        printf("Enter your desired time travel destination (in seconds): ");
        scanf("%d", &user_time);

        if (user_time == 0) {
            printf("You are already at the present time.\n");
        } else if (user_time < 0) {
            if (current_time + user_time >= events[0].time) {
                printf("You cannot travel back in time past the first event.\n");
            } else {
                current_time += user_time;
                printf("You have traveled back in time to %d.\n", current_time);
            }
        } else {
            if (current_time + user_time > MAX_TIME) {
                printf("You cannot travel forward in time past the maximum time limit.\n");
            } else if (current_time + user_time < events[0].time) {
                printf("There are no events before your desired time travel destination.\n");
            } else {
                current_time += user_time;
                int i;
                for (i = 0; i < num_events; i++) {
                    if (events[i].time == current_time) {
                        printf("You have arrived at event %s.\n", events[i].description);
                    }
                }
            }
        }
    }

    return 0;
}