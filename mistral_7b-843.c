//MISTRAL-7B DATASET v1.0 Category: Time Travel Simulator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TIME 100
#define MAX_EVENTS 20

typedef struct {
    char name[50];
    int time;
} Event;

Event events[MAX_EVENTS];
int current_time = 0;

void print_events() {
    int i;
    printf("Events at time %d:\n", current_time);
    for (i = 0; i < MAX_EVENTS && events[i].time <= current_time; i++) {
        printf("%s\n", events[i].name);
    }
}

void travel_back(int days) {
    current_time -= days * 24 * 60 * 60;
    printf("You have traveled %d days back in time\n", days);
    printf("Current time: %d\n", current_time);
}

void add_event(char* name, int time) {
    int i;
    for (i = 0; i < MAX_EVENTS && events[i].time < current_time; i++) {}
    strcpy(events[i].name, name);
    events[i].time = time;
}

int main() {
    int i, choice, days;

    add_event("Birth of Jesus", 4); // BC
    add_event("Invention of C", 1972);
    add_event("First C Compiler", 1973);
    add_event("First C Program", 1974);

    while (1) {
        print_events();
        printf("1. Travel back in time\n");
        printf("2. Add an event\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter number of days to travel back: ");
                scanf("%d", &days);
                travel_back(days);
                break;
            case 2:
                printf("Enter name of event: ");
                char name[50];
                scanf("%s", name);
                printf("Enter time of event: ");
                int time;
                scanf("%d", &time);
                add_event(name, time);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}