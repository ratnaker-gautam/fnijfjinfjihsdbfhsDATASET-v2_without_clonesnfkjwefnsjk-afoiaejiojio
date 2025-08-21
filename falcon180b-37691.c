//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 1000
#define MAX_TIME 1000000

typedef struct {
    time_t time;
    char *description;
} Event;

int main() {
    srand(time(NULL));

    int num_events = rand() % MAX_EVENTS + 1;
    Event events[MAX_EVENTS];

    for (int i = 0; i < num_events; i++) {
        events[i].time = rand() % MAX_TIME;
        events[i].description = (char *)malloc(50 * sizeof(char));
        sprintf(events[i].description, "Event %d", i + 1);
    }

    int choice;
    do {
        printf("Welcome to the Time Travel Simulator!\n");
        printf("You have %d events to attend.\n", num_events);
        printf("Enter your choice:\n");
        printf("1. Travel back in time\n");
        printf("2. Travel forward in time\n");
        printf("3. Quit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                travel_back_in_time(events, num_events);
                break;
            case 2:
                travel_forward_in_time(events, num_events);
                break;
            case 3:
                printf("Thank you for using the Time Travel Simulator!\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}

void travel_back_in_time(Event events[], int num_events) {
    time_t current_time = time(NULL);
    time_t destination_time = current_time - rand() % MAX_TIME;

    printf("You are traveling back in time to attend event %d...\n", rand() % num_events + 1);
    printf("You arrive at %s.\n", ctime(&destination_time));
}

void travel_forward_in_time(Event events[], int num_events) {
    time_t current_time = time(NULL);
    time_t destination_time = current_time + rand() % MAX_TIME;

    printf("You are traveling forward in time to attend event %d...\n", rand() % num_events + 1);
    printf("You arrive at %s.\n", ctime(&destination_time));
}