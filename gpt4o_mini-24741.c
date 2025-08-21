//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_YEARS 10

typedef struct {
    int year;
    char event[100];
} HistoricalEvent;

void displayWelcomeMessage() {
    printf("Welcome to the Time Travel Simulator!\n");
    printf("You can travel to the past or the future.\n");
    printf("Please enter a year (between 1900 and 2100): ");
}

void displayEvent(HistoricalEvent events[], int size, int year) {
    int found = 0;
    for (int i = 0; i < size; i++) {
        if (events[i].year == year) {
            printf("You have traveled to the year %d!\n", year);
            printf("Historical Event: %s\n", events[i].event);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("No historical event found for the year %d.\n", year);
    }
}

void initializeEvents(HistoricalEvent events[]) {
    events[0].year = 1969;
    strcpy(events[0].event, "First Moon Landing.");

    events[1].year = 1989;
    strcpy(events[1].event, "Fall of the Berlin Wall.");

    events[2].year = 2001;
    strcpy(events[2].event, "September 11 attacks in the USA.");

    events[3].year = 2020;
    strcpy(events[3].event, "Global pandemic of COVID-19.");

    events[4].year = 2050;
    strcpy(events[4].event, "Projected technological singularity.");

    events[5].year = 2022;
    strcpy(events[5].event, "Increased space exploration initiatives.");

    events[6].year = 2008;
    strcpy(events[6].event, "Global financial crisis.");

    events[7].year = 1994;
    strcpy(events[7].event, "Introduction of the World Wide Web.");

    events[8].year = 1914;
    strcpy(events[8].event, "Start of World War I.");

    events[9].year = 1945;
    strcpy(events[9].event, "End of World War II and formation of the United Nations.");
}

int main() {
    HistoricalEvent events[MAX_YEARS];
    initializeEvents(events);

    displayWelcomeMessage();

    int year;
    scanf("%d", &year);

    if (year < 1900 || year > 2100) {
        printf("Invalid year. Please enter a year between 1900 and 2100.\n");
        return EXIT_FAILURE;
    }

    displayEvent(events, MAX_YEARS, year);

    printf("Thank you for using the Time Travel Simulator!\n");
    return EXIT_SUCCESS;
}