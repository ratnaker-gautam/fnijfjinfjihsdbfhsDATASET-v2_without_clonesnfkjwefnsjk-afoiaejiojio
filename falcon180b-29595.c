//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_EVENTS 1000
#define MAX_EVENT_LENGTH 100

typedef struct {
    char *description;
    time_t timestamp;
} Event;

int main() {
    srand(time(NULL));
    int num_events = rand() % 10 + 1;
    Event events[MAX_EVENTS];
    for (int i = 0; i < num_events; i++) {
        events[i].description = (char *)malloc(MAX_EVENT_LENGTH * sizeof(char));
        events[i].timestamp = time(NULL) + rand() % 86400; // Add a random number of seconds (up to 1 day) to the current time
        sprintf(events[i].description, "Event %d: %s", i + 1, ctime(&events[i].timestamp));
    }
    int choice;
    do {
        printf("Welcome to the Time Travel Simulator!\n");
        printf("Please choose an event to attend:\n");
        for (int i = 0; i < num_events; i++) {
            printf("%d. %s\n", i + 1, events[i].description);
        }
        printf("0. Go back in time\n");
        scanf("%d", &choice);
        if (choice >= 1 && choice <= num_events) {
            time_t target_time = events[choice - 1].timestamp;
            time_travel(target_time);
        } else if (choice == 0) {
            time_travel(events[num_events - 1].timestamp - 86400); // Go back 1 day from the last event
        }
    } while (choice!= 0);
    return 0;
}

void time_travel(time_t target_time) {
    struct tm *target_tm = localtime(&target_time);
    printf("You have traveled back in time to %s!\n", ctime(&target_time));
    sleep(3); // Pause for a moment to let the user read the message
    system("clear"); // Clear the console
    printf("The current date and time is: %s\n", ctime(&target_time));
    sleep(3); // Pause again
    system("clear"); // Clear the console again
    return;
}