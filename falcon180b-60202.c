//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 100

struct event {
    time_t timestamp;
    char *description;
};

int main() {
    struct event events[MAX_EVENTS];
    int num_events = 0;

    srand(time(NULL));

    printf("Welcome to the Time Travel Simulator!\n");
    printf("You have %d events to record.\n", MAX_EVENTS);

    while (num_events < MAX_EVENTS) {
        time_t current_time = time(NULL);
        struct tm *current_tm = localtime(&current_time);

        printf("Current time: %s\n", asctime(current_tm));

        char input[80];
        printf("Enter an event that happened at this time (or press enter to skip): ");
        fgets(input, sizeof(input), stdin);

        if (strlen(input) > 0) {
            events[num_events].timestamp = current_time;
            events[num_events].description = strdup(input);
            num_events++;
        }
    }

    printf("\nYour recorded events:\n");

    for (int i = 0; i < num_events; i++) {
        printf("%s - %s\n", ctime(&events[i].timestamp), events[i].description);
    }

    printf("\nNow, let's travel through time!\n");

    int destination_index;
    printf("Enter the index of the event you want to travel to (0-%d): ", num_events - 1);
    scanf("%d", &destination_index);

    time_t destination_time = events[destination_index].timestamp;

    printf("Traveling to %s...\n", ctime(&destination_time));

    sleep(rand() % 5 + 1); // simulate time travel

    printf("\nYou have arrived at %s!\n", ctime(&destination_time));

    return 0;
}