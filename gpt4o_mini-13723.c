//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_YEARS 1000

typedef struct {
    int year;
    char event[100];
} HistoricalEvent;

typedef struct {
    int current_year;
    HistoricalEvent history[MAX_YEARS];
    int event_count;
} TimeMachine;

void initialize_time_machine(TimeMachine *tm) {
    tm->current_year = 2023;
    tm->event_count = 0;
    strcpy(tm->history[tm->event_count].event, "Current Year");
    tm->history[tm->event_count].year = 2023;
    tm->event_count++;
}

void add_event(TimeMachine *tm, int year, const char *event_description) {
    if (tm->event_count < MAX_YEARS) {
        tm->history[tm->event_count].year = year;
        strncpy(tm->history[tm->event_count].event, event_description, 99);
        tm->history[tm->event_count].event[99] = '\0'; // Ensure null termination
        tm->event_count++;
    } else {
        printf("Event storage full!\n");
    }
}

void display_history(const TimeMachine *tm) {
    printf("\nHistorical Timeline:\n");
    for (int i = 0; i < tm->event_count; i++) {
        printf("Year: %d - Event: %s\n", tm->history[i].year, tm->history[i].event);
    }
}

void travel_to_year(TimeMachine *tm, int year) {
    if (year < 0 || year > 9999) {
        printf("Error: Year out of range!\n");
        return;
    }

    printf("Traveling to the year %d...\n", year);
    tm->current_year = year;

    // Check if an event exists for the current year
    for (int i = 0; i < tm->event_count; i++) {
        if (tm->history[i].year == year) {
            printf("You arrived in the year %d. Event: %s\n", year, tm->history[i].event);
            return;
        }
    }

    printf("You arrived in the year %d, but no historical events are recorded.\n", year);
}

void display_menu() {
    printf("\n=== Time Travel Simulator ===\n");
    printf("1. Travel to a specific year\n");
    printf("2. Add historical event\n");
    printf("3. Display historical timeline\n");
    printf("4. Exit\n");
    printf("============================\n");
}

int main() {
    TimeMachine tm;
    initialize_time_machine(&tm);

    add_event(&tm, 1776, "Declaration of Independence");
    add_event(&tm, 1865, "End of the American Civil War");
    add_event(&tm, 1969, "First Moon Landing");
    add_event(&tm, 1989, "Fall of the Berlin Wall");
    add_event(&tm, 2000, "Y2K scare");

    int choice, year;
    char event_description[100];

    while (1) {
        display_menu();
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter year to travel to: ");
                scanf("%d", &year);
                travel_to_year(&tm, year);
                break;
            case 2:
                printf("Enter year of the event: ");
                scanf("%d", &year);
                printf("Enter event description: ");
                getchar(); // consume the leftover newline
                fgets(event_description, 100, stdin);
                event_description[strcspn(event_description, "\n")] = 0; // remove newline character
                add_event(&tm, year, event_description);
                break;
            case 3:
                display_history(&tm);
                break;
            case 4:
                printf("Exiting Time Travel Simulator. Safe travels!\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
    }
    
    return 0;
}