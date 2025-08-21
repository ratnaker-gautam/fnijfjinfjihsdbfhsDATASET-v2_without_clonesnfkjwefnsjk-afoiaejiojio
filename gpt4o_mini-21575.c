//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_HISTORY 10
#define MAX_YEAR 3023
#define MIN_YEAR 1923

typedef struct {
    int year;
    char event[100];
} TimeTravelEvent;

typedef struct {
    TimeTravelEvent history[MAX_HISTORY];
    int count;
} TimeTravelHistory;

void initializeHistory(TimeTravelHistory *history) {
    history->count = 0;
}

void addEvent(TimeTravelHistory *history, int year, const char *event) {
    if (history->count < MAX_HISTORY) {
        history->history[history->count].year = year;
        strncpy(history->history[history->count].event, event, sizeof(history->history[history->count].event) - 1);
        history->history[history->count].event[sizeof(history->history[history->count].event) - 1] = '\0';
        history->count++;
    } else {
        printf("History log is full. Can't add more events.\n");
    }
}

void displayEvents(const TimeTravelHistory *history) {
    if (history->count == 0) {
        printf("No events in travel history.\n");
        return;
    }

    printf("Time Travel History:\n");
    for (int i = 0; i < history->count; i++) {
        printf("%d: %s\n", history->history[i].year, history->history[i].event);
    }
}

int validateYear(int year) {
    return year >= MIN_YEAR && year <= MAX_YEAR;
}

void timeTravelTo(int year, TimeTravelHistory *history) {
    if (validateYear(year)) {
        printf("Traveling to the year %d...\n", year);
        // Simulate some event upon arrival.
        if (year == 1969) {
            addEvent(history, year, "Witnessed the first moon landing!");
        } else if (year == 1776) {
            addEvent(history, year, "Observed the signing of the Declaration of Independence.");
        } else {
            addEvent(history, year, "Explored the year without notable events logged.");
        }
    } else {
        printf("Invalid year! Please choose a year between %d and %d.\n", MIN_YEAR, MAX_YEAR);
    }
}

void displayIntro() {
    printf("=== Time Travel Simulator ===\n");
    printf("Welcome, Time Traveler!\n");
    printf("You can travel through time between %d and %d.\n", MIN_YEAR, MAX_YEAR);
    printf("Try to visit historically significant events or explore unknown times!\n");
    printf("Type 'exit' to quit.\n\n");
}

int main() {
    TimeTravelHistory history;
    initializeHistory(&history);
    char input[10];

    displayIntro();

    while (1) {
        printf("Enter a year to travel to (or type 'history' to see past events): ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove trailing newline

        if (strcmp(input, "exit") == 0) {
            printf("Thank you for using the Time Travel Simulator. Farewell!\n");
            break;
        } else if (strcmp(input, "history") == 0) {
            displayEvents(&history);
        } else {
            int year = atoi(input);
            timeTravelTo(year, &history);
        }
    }

    return 0;
}