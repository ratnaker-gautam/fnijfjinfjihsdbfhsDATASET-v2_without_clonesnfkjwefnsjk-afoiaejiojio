//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100

struct event {
    time_t timestamp;
    char* description;
};

int main() {
    srand(time(NULL));
    int num_events = rand() % MAX_EVENTS + 1;
    struct event* events = malloc(num_events * sizeof(struct event));

    for (int i = 0; i < num_events; i++) {
        events[i].timestamp = rand() % (time(NULL) - 1000000) + 1000000;
        events[i].description = malloc(50 * sizeof(char));
        sprintf(events[i].description, "Event %d occurred at %ld", i+1, events[i].timestamp);
    }

    int choice;
    do {
        printf("\nWelcome to the Time Travel Simulator!\n");
        printf("You have %d events to choose from:\n", num_events);

        for (int i = 0; i < num_events; i++) {
            printf("%d. %s\n", i+1, events[i].description);
        }

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        if (choice >= 1 && choice <= num_events) {
            time_t target_time = events[choice-1].timestamp;
            time_travel(target_time);
        } else {
            printf("Invalid choice.\n");
        }
    } while (1);

    free(events);
    return 0;
}

void time_travel(time_t target_time) {
    time_t current_time = time(NULL);
    time_t diff = target_time - current_time;

    if (diff < 0) {
        printf("You cannot travel back in time.\n");
        return;
    }

    printf("You are now traveling through time...\n");
    for (int i = 0; i < abs(diff); i++) {
        if (i % 10 == 0) {
            printf("%ld seconds remaining...\n", abs(diff) - i);
        }
        sleep(1);
    }

    printf("You have arrived at %s.\n", ctime(&target_time));
}