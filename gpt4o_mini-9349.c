//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EVENTS 5
#define MAX_YEARS 5

typedef struct {
    int year;
    char events[MAX_EVENTS][256];
    int event_count;
} TimePeriod;

void initialize_time_periods(TimePeriod *periods) {
    // Example time periods and their events
    periods[0].year = 1920;
    periods[0].event_count = 3;
    strcpy(periods[0].events[0], "The 19th Amendment is ratified");
    strcpy(periods[0].events[1], "The first radio commercial is broadcast");
    strcpy(periods[0].events[2], "The Prohibition era begins");

    periods[1].year = 1969;
    periods[1].event_count = 3;
    strcpy(periods[1].events[0], "Apollo 11 moon landing");
    strcpy(periods[1].events[1], " Woodstock Music Festival");
    strcpy(periods[1].events[2], "The first message is sent over ARPANET");

    periods[2].year = 1989;
    periods[2].event_count = 2;
    strcpy(periods[2].events[0], "The Berlin Wall falls");
    strcpy(periods[2].events[1], "The World Wide Web is invented");

    periods[3].year = 2000;
    periods[3].event_count = 3;
    strcpy(periods[3].events[0], "Y2K bug feared, but does not cause issues");
    strcpy(periods[3].events[1], "George W. Bush becomes president");
    strcpy(periods[3].events[2], "The first iPod is released");

    periods[4].year = 2020;
    periods[4].event_count = 2;
    strcpy(periods[4].events[0], "COVID-19 pandemic begins");
    strcpy(periods[4].events[1], "Black Lives Matter protests spark globally");
}

void travel_back_in_time(TimePeriod *periods, int year) {
    int found = 0;
    for (int i = 0; i < MAX_YEARS; i++) {
        if (periods[i].year == year) {
            found = 1;
            printf("Welcome to the year %d!\n\n", year);
            printf("Events that happened in %d:\n", year);
            for (int j = 0; j < periods[i].event_count; j++) {
                printf("- %s\n", periods[i].events[j]);
            }
            break;
        }
    }
    if (!found) {
        printf("Sorry, time travel to the year %d is not available.\n", year);
    }
}

int main() {
    TimePeriod periods[MAX_YEARS];
    initialize_time_periods(periods);

    int year;
    printf("Welcome to the Time Travel Simulator!\n");
    printf("Please enter a year you would like to visit (1920, 1969, 1989, 2000, 2020): ");
    scanf("%d", &year);

    travel_back_in_time(periods, year);

    printf("\nThank you for using the Time Travel Simulator! Enjoy your adventure!\n");
    return 0;
}