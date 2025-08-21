//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_TIME 1000
#define MAX_EVENTS 100

typedef struct {
    int time;
    char *description;
} event_t;

event_t events[MAX_EVENTS];
int num_events = 0;

void add_event(int time, char *description) {
    if (num_events >= MAX_EVENTS) {
        printf("Error: too many events.\n");
        return;
    }

    events[num_events].time = time;
    events[num_events].description = strdup(description);
    num_events++;
}

void time_travel(int target_time) {
    int i;
    for (i = 0; i < num_events; i++) {
        if (events[i].time == target_time) {
            printf("%s\n", events[i].description);
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    add_event(0, "The world as we know it ends in a catastrophic event.");
    add_event(50, "Survivors band together to form small communities.");
    add_event(100, "A new threat emerges, forcing communities to unite.");
    add_event(200, "A glimmer of hope appears as a possible cure is discovered.");
    add_event(500, "The cure proves successful and humanity begins to rebuild.");
    add_event(1000, "A new era of peace and prosperity dawns on the world.");

    int choice, target_time;

    printf("Welcome to the Post-Apocalyptic Time Travel Simulator!\n");
    printf("Enter your choice:\n");
    printf("1. Travel to a specific time\n");
    printf("2. Travel to a random time\n");
    printf("3. Exit\n");

    scanf("%d", &choice);

    if (choice == 1) {
        printf("Enter the target time (0-1000): ");
        scanf("%d", &target_time);
        time_travel(target_time);
    } else if (choice == 2) {
        target_time = rand() % MAX_TIME;
        time_travel(target_time);
    } else if (choice == 3) {
        printf("Exiting...\n");
    } else {
        printf("Invalid choice.\n");
    }

    return 0;
}