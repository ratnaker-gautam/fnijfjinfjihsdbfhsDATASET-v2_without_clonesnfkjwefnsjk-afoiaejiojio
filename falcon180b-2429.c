//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 1000

typedef struct {
    time_t timestamp;
    char *description;
} Event;

Event events[MAX_EVENTS];
int num_events = 0;

void add_event(char *description) {
    if (num_events >= MAX_EVENTS) {
        printf("Error: Too many events.\n");
        return;
    }
    time_t now = time(NULL);
    events[num_events].timestamp = now;
    events[num_events].description = description;
    num_events++;
}

void print_events() {
    for (int i = 0; i < num_events; i++) {
        printf("%s (%ld)\n", events[i].description, events[i].timestamp);
    }
}

int main() {
    add_event("Program started");

    int choice;
    while (1) {
        printf("\nTime Travel Simulator\n");
        printf("1. Add event\n");
        printf("2. Print events\n");
        printf("3. Time travel\n");
        printf("4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char description[100];
                printf("Enter event description: ");
                scanf("%s", description);
                add_event(description);
                break;
            case 2:
                print_events();
                break;
            case 3:
                int target_index;
                printf("Enter target event index: ");
                scanf("%d", &target_index);
                if (target_index >= 0 && target_index < num_events) {
                    time_t target_time = events[target_index].timestamp;
                    time_t current_time = time(NULL);
                    time_t delta_time = target_time - current_time;
                    if (delta_time > 0) {
                        printf("Time traveling to %s (%ld)...\n", events[target_index].description, target_time);
                        sleep(delta_time);
                    } else {
                        printf("Error: Target time is in the past.\n");
                    }
                } else {
                    printf("Error: Invalid target event index.\n");
                }
                break;
            case 4:
                exit(0);
            default:
                printf("Error: Invalid choice.\n");
        }
    }

    return 0;
}