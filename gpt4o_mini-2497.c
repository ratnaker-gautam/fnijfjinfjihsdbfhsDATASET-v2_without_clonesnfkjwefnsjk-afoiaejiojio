//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define MAX_HISTORIES 10
#define TIME_UNITS 100

typedef struct {
    int year;
    int month;
    int day;
    char event[256];
} TemporalEvent;

TemporalEvent timeline[TIME_UNITS];
int current_position = 0;
int historical_count = 0;

void initializeTimeline() {
    for (int i = 0; i < TIME_UNITS; i++) {
        timeline[i].year = 0;
        timeline[i].month = 0;
        timeline[i].day = 0;
        timeline[i].event[0] = '\0';
    }
}

void recordEvent(int year, int month, int day, const char* event) {
    if (current_position < TIME_UNITS) {
        timeline[current_position].year = year;
        timeline[current_position].month = month;
        timeline[current_position].day = day;
        strncpy(timeline[current_position].event, event, sizeof(timeline[current_position].event) - 1);
        timeline[current_position].event[sizeof(timeline[current_position].event) - 1] = '\0';
        current_position++;
        historical_count++;
    } else {
        printf("Timeline is full! Cannot record more events.\n");
    }
}

void displayTimeline() {
    printf("\n=== Time Travel Timeline ===\n");
    for (int i = 0; i < current_position; i++) {
        printf("Date: %04d-%02d-%02d - Event: %s\n", 
                timeline[i].year, timeline[i].month, timeline[i].day, timeline[i].event);
    }
}

void timeTravel(int years) {
    if (current_position <= 0) {
        printf("No events recorded. Unable to time travel.\n");
        return;
    }

    int target_year = timeline[current_position - 1].year + years;
    
    for (int i = 0; i < current_position; i++) {
        if (timeline[i].year == target_year) {
            printf("You've traveled to %d-%02d-%02d where the event is: %s\n", 
                    timeline[i].year, timeline[i].month, timeline[i].day, timeline[i].event);
            return;
        }
    }

    printf("No events found for the year %d. You are all alone in time!\n", target_year);
}

void buryThePast() {
    current_position = 0; // Resetting the time.
    printf("All recorded events have been erased. Burying the past is complete.\n");
}

int main() {
    int choice;
    initializeTimeline();

    do {
        printf("\n--- Time Travel Simulator ---\n");
        printf("1. Record an event\n");
        printf("2. Display timeline\n");
        printf("3. Time travel\n");
        printf("4. Bury the past\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // To catch the new line character after choice input.

        switch (choice) {
            case 1: {
                int year, month, day;
                char event[256];
                printf("Enter year (YYYY): ");
                scanf("%d", &year);
                printf("Enter month (MM): ");
                scanf("%d", &month);
                printf("Enter day (DD): ");
                scanf("%d", &day);
                printf("Describe the event: ");
                getchar(); // Consume newline
                fgets(event, sizeof(event), stdin);
                event[strcspn(event, "\n")] = 0; // Strip newline
                recordEvent(year, month, day, event);
                break;
            }
            case 2:
                displayTimeline();
                break;
            case 3: {
                int years;
                printf("How many years into the future (positive) or past (negative) do you want to travel? ");
                scanf("%d", &years);
                timeTravel(years);
                break;
            }
            case 4:
                buryThePast();
                break;
            case 5:
                printf("Exiting the time travel simulator. Good luck with the present!\n");
                break;
            default:
                printf("Invalid choice. They are watching you, be careful.\n");
        }
    } while (choice != 5);

    return 0;
}