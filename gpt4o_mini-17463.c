//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_YEARS 10000
#define MAX_EVENTS 100

typedef struct {
    int year;
    char description[256];
} Event;

typedef struct {
    Event events[MAX_EVENTS];
    int count;
} TimeTravelHistory;

void add_event(TimeTravelHistory *history, int year, const char *description) {
    if (history->count < MAX_EVENTS) {
        history->events[history->count].year = year;
        strncpy(history->events[history->count].description, description, sizeof(history->events[history->count].description) - 1);
        history->events[history->count].description[sizeof(history->events[history->count].description) - 1] = '\0'; // Ensure null termination
        history->count++;
    } else {
        printf("Event history is full!\n");
    }
}

void display_events(const TimeTravelHistory *history) {
    printf("\nTime Travel Event History:\n");
    for (int i = 0; i < history->count; i++) {
        printf("%d: %s\n", history->events[i].year, history->events[i].description);
    }
}

void time_travel(int target_year, TimeTravelHistory *history) {
    printf("\nTraveling to the year %d...\n", target_year);

    if (target_year < -5000 || target_year > 5000) {
        printf("Year out of bounds! Please choose a year between -5000 and 5000.\n");
        return;
    }

    // Simulate time travel by accessing the event history
    for (int year = -5000; year <= 5000; year++) {
        if (year == target_year) {
            printf("You've arrived at the year %d.\n", target_year);
            display_events(history);
            return;
        }
    }
}

int main() {
    TimeTravelHistory history;
    history.count = 0;

    // Populate the event history
    add_event(&history, 1066, "Battle of Hastings.");
    add_event(&history, 1776, "Declaration of Independence.");
    add_event(&history, 1969, "First Moon Landing.");
    add_event(&history, 1989, "Fall of the Berlin Wall.");
    add_event(&history, 2000, "Y2K scare.");
    add_event(&history, 2020, "Global pandemic declared.");
    add_event(&history, 2050, "Colonization of Mars.");
    
    int choice;
    int target_year;

    // Main menu
    while (1) {
        printf("\n--- Peaceful Time Travel Simulator ---\n");
        printf("1. Travel to a specific year\n");
        printf("2. Show historical events\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the year you want to travel to (-5000 to 5000): ");
                scanf("%d", &target_year);
                time_travel(target_year, &history);
                break;
            case 2:
                display_events(&history);
                break;
            case 3:
                printf("Exiting the Time Travel Simulator. Safe travels!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
    }

    return 0;
}