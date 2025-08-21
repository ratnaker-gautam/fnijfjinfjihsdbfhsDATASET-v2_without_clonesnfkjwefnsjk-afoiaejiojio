//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EVENTS 10

typedef struct {
    int year;
    char description[256];
} TimeEvent;

void initializeTimeEvents(TimeEvent events[]) {
    events[0].year = 0;
    strcpy(events[0].description, "The invention of the wheel.");
    
    events[1].year = 476;
    strcpy(events[1].description, "Fall of the Western Roman Empire.");
    
    events[2].year = 1066;
    strcpy(events[2].description, "The Norman Conquest of England.");
    
    events[3].year = 1776;
    strcpy(events[3].description, "The Declaration of Independence in the USA.");
    
    events[4].year = 1815;
    strcpy(events[4].description, "The Battle of Waterloo ends Napoleon's rule.");
    
    events[5].year = 1969;
    strcpy(events[5].description, "First humans land on the moon.");
    
    events[6].year = 2001;
    strcpy(events[6].description, "The introduction of the first iPod.");
    
    events[7].year = 2023;
    strcpy(events[7].description, "Current year; a time of exploration and innovation.");
    
    events[8].year = 2050;
    strcpy(events[8].description, "Humanity establishes a colony on Mars.");
    
    events[9].year = 3000;
    strcpy(events[9].description, "Humans have advanced to interstellar travel.");
}

void displayEvents(TimeEvent events[], int count) {
    printf("Time Travel Events:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. Year: %d - %s\n", i + 1, events[i].year, events[i].description);
    }
}

void travelToYear(TimeEvent events[], int choice) {
    if (choice < 1 || choice > MAX_EVENTS) {
        printf("Invalid choice! Please select a valid event.\n");
    } else {
        printf("\nTraveling to the year %d...\n", events[choice - 1].year);
        printf("Event: %s\n", events[choice - 1].description);
        printf("Time travel successful! Enjoy your stay!\n\n");
    }
}

int main() {
    TimeEvent events[MAX_EVENTS];
    int userChoice;
    initializeTimeEvents(events);

    while (1) {
        displayEvents(events, MAX_EVENTS);
        printf("Select a time travel destination (1 - %d) or %d to exit: ", MAX_EVENTS, MAX_EVENTS + 1);
        scanf("%d", &userChoice);

        if (userChoice == MAX_EVENTS + 1) {
            printf("Thank you for using the Time Travel Simulator! Safe travels!\n");
            break;
        }
        
        travelToYear(events, userChoice);
    }

    return 0;
}