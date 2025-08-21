//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 1000
#define MAX_EVENT_LENGTH 100

typedef struct {
    time_t timestamp;
    char description[MAX_EVENT_LENGTH];
} Event;

int main() {
    srand(time(NULL));

    Event events[MAX_EVENTS];
    int num_events = 0;

    while (num_events < MAX_EVENTS) {
        time_t timestamp = rand() % (time(NULL) + 1000);
        if (timestamp > time(NULL)) {
            continue;
        }

        char description[MAX_EVENT_LENGTH];
        snprintf(description, MAX_EVENT_LENGTH, "Event %d at %s", num_events + 1, ctime(&timestamp));

        events[num_events] = (Event) {
           .timestamp = timestamp,
           .description = description,
        };

        num_events++;
    }

    int choice;
    do {
        printf("\nTime Travel Simulator\n");
        printf("1. View events\n");
        printf("2. Time travel\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            for (int i = 0; i < num_events; i++) {
                printf("%d. %s\n", i + 1, events[i].description);
            }
            break;

        case 2:
            printf("Enter the event number you want to time travel to: ");
            int event_num;
            scanf("%d", &event_num);

            if (event_num >= 1 && event_num <= num_events) {
                time_t target_timestamp = events[event_num - 1].timestamp;
                time_travel(target_timestamp);
            } else {
                printf("Invalid event number.\n");
            }
            break;

        case 3:
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}

void time_travel(time_t target_timestamp) {
    time_t current_timestamp = time(NULL);
    time_t delta = target_timestamp - current_timestamp;

    if (delta > 0) {
        printf("Traveling forward in time by %ld seconds...\n", delta);
        sleep(delta);
    } else {
        printf("Traveling back in time by %ld seconds...\n", -delta);
        sleep(-delta);
    }

    printf("Arrived at %s.\n", ctime(&target_timestamp));
}