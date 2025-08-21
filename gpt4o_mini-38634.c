//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TIME_YEARS 5000
#define TIME_TRAVEL_HISTORY_LIMIT 10

typedef struct {
    int year;
    char event[256];
} HistoricalEvent;

HistoricalEvent history[MAX_TIME_YEARS];
int historyCount = 0;

void initializeHistory() {
    strcpy(history[historyCount].event, "Year 0 - The Birth of Time!");
    history[historyCount++].year = 0;

    strcpy(history[historyCount].event, "Year 1066 - The Norman Conquest of England.");
    history[historyCount++].year = 1066;

    strcpy(history[historyCount].event, "Year 1776 - American Declaration of Independence.");
    history[historyCount++].year = 1776;

    strcpy(history[historyCount].event, "Year 1865 - End of the American Civil War.");
    history[historyCount++].year = 1865;

    strcpy(history[historyCount].event, "Year 1969 - First Moon Landing.");
    history[historyCount++].year = 1969;

    strcpy(history[historyCount].event, "Year 2000 - The dawn of the new millennium.");
    history[historyCount++].year = 2000;

    // Add more historical events as desired
}

void travelThroughTime(int year) {
    printf("\n*** Time Travel Simulator ***\n");
    if (year < 0 || year >= MAX_TIME_YEARS) {
        printf("Invalid Year! Please enter a year between 0 and %d.\n", MAX_TIME_YEARS - 1);
        return;
    }

    printf("Traveling to the year %d...\n", year);

    int found = 0;
    for (int i = 0; i < historyCount; i++) {
        if (history[i].year == year) {
            printf("You have arrived at: %s\n", history[i].event);
            found = 1;
            break;
        }
    }
    
    if (!found) {
        printf("No significant events recorded for this year. Welcome to %d!\n", year);
    }
}

void showHistory() {
    printf("\n--- Historical Events ---\n");
    for (int i = 0; i < historyCount; i++) {
        printf("%d: %s\n", history[i].year, history[i].event);
    }
}

int main() {
    initializeHistory();
    int year;
    char choice[3];

    do {
        printf("\nWelcome to the Time Travel Simulator!\n");
        printf("Enter the year you wish to travel to (0 to %d): ", MAX_TIME_YEARS - 1);
        scanf("%d", &year);

        travelThroughTime(year);

        printf("Would you like to see the list of significant years? (yes/no): ");
        scanf("%s", choice);
        if (strcmp(choice, "yes") == 0) {
            showHistory();
        }

        printf("Do you want to travel to another year? (yes/no): ");
        scanf("%s", choice);
    } while (strcmp(choice, "yes") == 0);

    printf("Thank you for using the Time Travel Simulator! Safe travels!\n");
    return 0;
}