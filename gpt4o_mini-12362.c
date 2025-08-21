//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 10
#define MAX_DESC_LENGTH 200

typedef struct {
    char description[MAX_DESC_LENGTH];
    int year;
} Event;

typedef struct {
    Event timeline[MAX_EVENTS];
    int count;
} TimeMachine;

// Function Declarations
void initTimeMachine(TimeMachine *tm);
void addEvent(TimeMachine *tm, const char *description, int year);
void travelToYear(TimeMachine *tm, int year);
void displayEvents(TimeMachine *tm);
int getUserInput();

// Start of the program
int main() {
    TimeMachine tm;
    initTimeMachine(&tm);
    // Adding predefined events to the timeline
    addEvent(&tm, "The first successful flight", 1903);
    addEvent(&tm, "World War I begins", 1914);
    addEvent(&tm, "The first landing on the moon", 1969);
    addEvent(&tm, "The fall of the Berlin Wall", 1989);
    addEvent(&tm, "Artificial Intelligence achieves human-level performance", 2050);

    int choice;
    while(1) {
        printf("\nWelcome to the Time Travel Simulator!\n");
        printf("[1] Display Events\n");
        printf("[2] Travel to a Year\n");
        printf("[3] Exit\n");
        choice = getUserInput();

        switch(choice) {
            case 1:
                displayEvents(&tm);
                break;
            case 2: {
                int year;
                printf("Enter the year you wish to travel to: ");
                scanf("%d", &year);
                travelToYear(&tm, year);
                break;
            }
            case 3:
                printf("Thank you for using the Time Travel Simulator. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}

// Initialize the time machine
void initTimeMachine(TimeMachine *tm) {
    tm->count = 0;
}

// Add an event to the timeline
void addEvent(TimeMachine *tm, const char *description, int year) {
    if (tm->count < MAX_EVENTS) {
        strncpy(tm->timeline[tm->count].description, description, MAX_DESC_LENGTH);
        tm->timeline[tm->count].year = year;
        tm->count++;
    } else {
        printf("Cannot add more events to the timeline!\n");
    }
}

// Travel to a specified year
void travelToYear(TimeMachine *tm, int year) {
    printf("\nStarting time machine...\n");
    sleep(2);
    printf("Traveling to the year %d...\n", year);
    sleep(2);
    
    int found = 0;
    for (int i = 0; i < tm->count; i++) {
        if (tm->timeline[i].year == year) {
            printf("You have arrived in %d! Event: %s\n", year, tm->timeline[i].description);
            found = 1;
            break;
        }
    }
    
    if (!found) {
        printf("No significant events found for the year %d. Enjoy your time there!\n", year);
    }
}

// Display all events in the timeline
void displayEvents(TimeMachine *tm) {
    printf("\nTimeline of Events:\n");
    for (int i = 0; i < tm->count; i++) {
        printf("%d: %s\n", tm->timeline[i].year, tm->timeline[i].description);
    }
}

// Get user input for menu options
int getUserInput() {
    int choice;
    printf("Enter your choice: ");
    scanf("%d", &choice);
    return choice;
}