//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TIMESTAMPS 100

typedef struct {
    time_t timestamp;
    int event_type;
    char description[80];
} TimeTravelEvent;

TimeTravelEvent events[MAX_TIMESTAMPS];
int num_events = 0;

void add_event(int event_type, char* description) {
    if (num_events >= MAX_TIMESTAMPS) {
        printf("Event buffer is full.\n");
        return;
    }

    events[num_events].timestamp = time(NULL);
    events[num_events].event_type = event_type;
    strcpy(events[num_events].description, description);

    num_events++;
}

void print_events() {
    printf("Time Travel Event Log:\n");
    for (int i = 0; i < num_events; i++) {
        printf("%s - %s\n", ctime(&events[i].timestamp), events[i].description);
    }
}

int main() {
    add_event(1, "Start of program");

    int choice;
    while (1) {
        printf("\nWhat do you want to do?\n");
        printf("1. Add event\n2. Print event log\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char description[80];
                printf("Enter event description: ");
                scanf("%s", description);
                add_event(2, description);
                break;
            case 2:
                print_events();
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}