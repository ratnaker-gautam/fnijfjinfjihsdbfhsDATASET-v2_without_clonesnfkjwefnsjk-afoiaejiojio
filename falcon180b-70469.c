//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100
#define EVENT_SIZE 50

struct event {
    time_t time;
    char description[EVENT_SIZE];
};

int main() {
    struct event events[MAX_EVENTS];
    int num_events = 0;

    srand(time(NULL));

    // Initialize random seed based on current time

    for (int i = 0; i < MAX_EVENTS; i++) {
        events[i].time = rand() % 1000000000;
        events[i].description[0] = '\0';
    }

    int choice;
    do {
        printf("What do you want to do?\n");
        printf("1. Add event\n");
        printf("2. Remove event\n");
        printf("3. List events\n");
        printf("4. Time travel\n");
        printf("5. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter event description: ");
                scanf("%s", events[num_events].description);
                printf("Event added.\n");
                num_events++;
                break;
            case 2:
                printf("Enter event index to remove: ");
                scanf("%d", &choice);
                if (choice >= 0 && choice < num_events) {
                    events[choice].description[0] = '\0';
                    printf("Event removed.\n");
                } else {
                    printf("Invalid event index.\n");
                }
                break;
            case 3:
                printf("Events:\n");
                for (int i = 0; i < num_events; i++) {
                    printf("%ld: %s\n", events[i].time, events[i].description);
                }
                break;
            case 4:
                printf("Enter time to travel to (in seconds since epoch): ");
                scanf("%ld", &events[num_events].time);
                printf("Time travel initiated.\n");
                num_events++;
                break;
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 5);

    return 0;
}