//MISTRAL-7B DATASET v1.0 Category: Time Travel Simulator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DAYS 30
#define MAX_EVENTS 10

typedef struct {
    int day;
    char event[50];
} Event;

Event events[MAX_DAYS][MAX_EVENTS];

void print_events(int day) {
    printf("\nEvents on day %d:\n", day);
    for (int i = 0; i < MAX_EVENTS; i++) {
        if (events[day][i].day == day) {
            printf("- %s\n", events[day][i].event);
        }
    }
}

void change_event(int day, int index, char *new_event) {
    strcpy(events[day][index].event, new_event);
}

void simulate_ripple_effect(int day_changed, int index_changed) {
    for (int i = day_changed + 1; i <= MAX_DAYS; i++) {
        for (int j = 0; j < MAX_EVENTS; j++) {
            if (events[i][j].day == i && strcmp(events[i][j].event, events[day_changed][index_changed].event) != 0) {
                printf("\nRipple Effect:\n");
                printf("- Event on day %d changed from '%s' to '%s'. This affected event on day %d.\n", day_changed, events[day_changed][index_changed].event, events[day_changed][index_changed].event, i);
                print_events(i);
                exit(1);
            }
        }
    }
}

int main() {
    int day, index, days_back, index_event;
    char new_event[50];

    for (int i = 0; i < MAX_DAYS; i++) {
        for (int j = 0; j < MAX_EVENTS; j++) {
            events[i][j].day = -1;
        }
    }

    printf("Welcome to the Time Travel Simulator!\n");

    while (1) {
        printf("\nEnter the number of days you want to go back in time: ");
        scanf("%d", &days_back);

        if (days_back < 0 || days_back > MAX_DAYS) {
            printf("Invalid number of days. Please try again.\n");
            continue;
        }

        printf("Enter the event you want to change on that day: ");
        scanf("%s", new_event);

        for (int i = MAX_DAYS; i >= days_back; i--) {
            for (int j = 0; j < MAX_EVENTS; j++) {
                if (events[i][j].day == i) {
                    index = j;
                    break;
                }
            }
        }

        change_event(days_back, index, new_event);
        print_events(days_back);

        simulate_ripple_effect(days_back, index);

        break;
    }

    return 0;
}