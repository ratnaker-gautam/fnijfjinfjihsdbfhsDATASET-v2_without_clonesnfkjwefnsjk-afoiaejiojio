//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 100

struct event {
    time_t timestamp;
    char description[100];
};

int num_events = 0;
struct event events[MAX_EVENTS];

void add_event(char* description) {
    if (num_events >= MAX_EVENTS) {
        printf("Error: Too many events.\n");
        exit(1);
    }
    events[num_events].timestamp = time(NULL);
    strcpy(events[num_events].description, description);
    num_events++;
}

void print_events() {
    printf("Time Travel Simulator\n");
    for (int i = 0; i < num_events; i++) {
        printf("%s - %s\n", ctime(&events[i].timestamp), events[i].description);
    }
}

int main() {
    printf("Welcome to the Time Travel Simulator!\n");
    printf("Please enter your name:\n");
    char name[100];
    scanf("%s", name);
    printf("Hello, %s! You are now a time traveler.\n", name);

    int choice;
    do {
        printf("What would you like to do?\n");
        printf("1. Travel to a specific time\n");
        printf("2. Travel back in time\n");
        printf("3. Travel forward in time\n");
        printf("4. View past events\n");
        printf("5. Quit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the target time (YYYY-MM-DD HH:MM:SS):\n");
                char target_time[100];
                scanf("%s", target_time);
                time_t target_timestamp = strptime(target_time, "%Y-%m-%d %H:%M:%S", NULL);
                if (target_timestamp == -1) {
                    printf("Invalid time format.\n");
                } else {
                    printf("Traveling to %s...\n", target_time);
                    time_travel(target_timestamp);
                }
                break;
            case 2:
                time_travel(-60);
                break;
            case 3:
                time_travel(60);
                break;
            case 4:
                print_events();
                break;
            case 5:
                printf("Goodbye, %s!\n", name);
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 5);

    return 0;
}

void time_travel(int seconds) {
    time_t target_time = time(NULL) + seconds;
    time_t current_time = time(NULL);
    while (current_time < target_time) {
        current_time = time(NULL);
    }
    printf("Arrived at %s\n", ctime(&current_time));
    add_event("Arrived at target time");
}