//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_YEARS 10
#define MAX_EVENTS 5

typedef struct {
    int year;
    char event[MAX_EVENTS][100];
} YearEvent;

void displayTimeMachine(YearEvent years[], int numYears) {
    printf("\nWelcome to the Time Travel Simulator!\n");
    printf("---------------------------------------\n");
    printf("Select a year (from your choices):\n");
    for (int i = 0; i < numYears; i++) {
        printf("%d. %d\n", i + 1, years[i].year);
    }
    printf("Enter your choice (1-%d): ", numYears);
}

void displayEvents(YearEvent yearEvent) {
    printf("\nYou have traveled to the year %d!\n", yearEvent.year);
    printf("Major Events:\n");
    for (int i = 0; i < MAX_EVENTS; i++) {
        if (strlen(yearEvent.event[i]) > 0) {
            printf("- %s\n", yearEvent.event[i]);
        }
    }
}

void initializeYears(YearEvent years[], int *numYears) {
    years[0].year = 1776;
    strcpy(years[0].event[0], "Declaration of Independence");
    strcpy(years[0].event[1], "First US Army is formed");

    years[1].year = 1865;
    strcpy(years[1].event[0], "End of the Civil War");
    strcpy(years[1].event[1], "Assassination of Abraham Lincoln");

    years[2].year = 1929;
    strcpy(years[2].event[0], "Stock Market Crash");
    strcpy(years[2].event[1], "Beginning of the Great Depression");

    years[3].year = 1969;
    strcpy(years[3].event[0], "First man on Moon");
    strcpy(years[3].event[1], "Woodstock Festival");

    years[4].year = 1989;
    strcpy(years[4].event[0], "Fall of the Berlin Wall");
    strcpy(years[4].event[1], "End of Cold War");

    years[5].year = 2001;
    strcpy(years[5].event[0], "September 11 Attacks");
    strcpy(years[5].event[1], "Launch of Wikipedia");

    years[6].year = 2008;
    strcpy(years[6].event[0], "Global Financial Crisis");
    strcpy(years[6].event[1], "Election of Barack Obama");
    
    years[7].year = 2016;
    strcpy(years[7].event[0], "Brexit Referendum");
    strcpy(years[7].event[1], "Rise of Social Media Influence");

    years[8].year = 2020;
    strcpy(years[8].event[0], "COVID-19 Pandemic");
    strcpy(years[8].event[1], "Global Vaccination Efforts");

    years[9].year = 2023;
    strcpy(years[9].event[0], "Continued Technological Advancement");
    strcpy(years[9].event[1], "Focus on Climate Change Initiatives");

    *numYears = MAX_YEARS;
}

int main() {
    YearEvent years[MAX_YEARS];
    int numYears;

    srand(time(NULL)); // Seed for randomness
    initializeYears(years, &numYears);

    int choice;
    while (1) {
        displayTimeMachine(years, numYears);
        scanf("%d", &choice);

        if (choice < 1 || choice > numYears) {
            printf("Invalid choice! Please try again.\n");
            continue;
        }
        
        displayEvents(years[choice - 1]);

        char continueChoice[3];
        printf("\nDo you want to travel to another year? (yes/no): ");
        scanf("%s", continueChoice);

        if (strcasecmp(continueChoice, "no") == 0) {
            printf("Thank you for using the Time Travel Simulator! Have a great day!\n");
            break;
        }
    }

    return 0;
}