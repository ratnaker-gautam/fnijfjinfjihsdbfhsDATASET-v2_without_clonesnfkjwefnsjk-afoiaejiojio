//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_EVENTS 10
#define TIME_TRAVEL_SUCCESS "Time travel successful! Welcome to the year "
#define TIME_TRAVEL_FAIL "Time travel failed! No temporal shifts made."
#define TIME_TRAVEL_OPTIONS "Choose an option (1-4):\n1. Travel to the past\n2. Travel to the future\n3. View historical events\n4. Exit"
#define MAX_DESC_LENGTH 256

typedef struct {
    char event_description[MAX_DESC_LENGTH];
    int year;
} Event;

Event timeline[MAX_EVENTS];
int event_count = 0;

void initialize_events() {
    strcpy(timeline[0].event_description, "The Neon Uprising begins.");
    timeline[0].year = 2025;

    strcpy(timeline[1].event_description, "AI takes over major cities.");
    timeline[1].year = 2035;

    strcpy(timeline[2].event_description, "The great cyber blackout.");
    timeline[2].year = 2045;

    strcpy(timeline[3].event_description, "Humans and androids coexist.");
    timeline[3].year = 2055;

    strcpy(timeline[4].event_description, "The Rise of the Cybernetic Rebellion.");
    timeline[4].year = 2065;

    strcpy(timeline[5].event_description, "The Great Hack of 2070.");
    timeline[5].year = 2070;

    strcpy(timeline[6].event_description, "The Treaty of Neo-Tokyo.");
    timeline[6].year = 2080;

    event_count = 7; // Total number of predefined events
}

void view_historical_events() {
    printf("\n--- Historical Events ---\n");
    for (int i = 0; i < event_count; i++) {
        printf("Year %d: %s\n", timeline[i].year, timeline[i].event_description);
    }
}

void travel_time(int direction, int target_year) {
    if (direction == 1) {
        // Traveling to the past
        int delta = 2025 - target_year;
        if (delta >= 0) {
            printf("%s%d. Get ready to jump!\n", TIME_TRAVEL_SUCCESS, target_year);
            sleep(2);
            printf("You have arrived at the year %d where %s.\n", target_year, timeline[target_year - 2025].event_description);
        } else {
            printf("%s\n", TIME_TRAVEL_FAIL);
        }
    } else {
        // Traveling to the future
        int delta = target_year - 2025;
        if (delta > 0) {
            printf("%s%d. Get ready to jump!\n", TIME_TRAVEL_SUCCESS, target_year);
            sleep(2);
            printf("You have arrived at the year %d where %s.\n", target_year, (target_year  == 2035 ? timeline[1].event_description : (target_year == 2045 ? timeline[2].event_description : (target_year == 2055 ? timeline[3].event_description : (target_year == 2065 ? timeline[4].event_description : (target_year == 2070 ? timeline[5].event_description : timeline[6].event_description))))));
        } else {
            printf("%s\n", TIME_TRAVEL_FAIL);
        }
    }
}

int main() {
    int choice, target_year;
    initialize_events();

    while (1) {
        printf("\n--- Cyber Time Travel Simulator ---\n");
        printf("%s\n", TIME_TRAVEL_OPTIONS);
        scanf("%d", &choice);

        switch (choice) {
            case 1: // Travel to the past
                printf("Enter the year to travel to (2025-2070): ");
                scanf("%d", &target_year);
                travel_time(1, target_year);
                break;
            case 2: // Travel to the future
                printf("Enter the year to travel to (2025-2080): ");
                scanf("%d", &target_year);
                travel_time(2, target_year);
                break;
            case 3: // View historical events
                view_historical_events();
                break;
            case 4: // Exit
                printf("Exiting the Cyber Time Travel Simulator. Stay safe in the neon world!\n");
                return 0;
            default:
                printf("Invalid option. Please choose again.\n");
        }
    }

    return 0;
}