//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_YEARS 10000
#define TIME_TRAVEL_OPTIONS 5

typedef struct {
    char event[100];
    int year;
} TimeEvent;

typedef struct {
    TimeEvent timeline[MAX_YEARS];
    int eventCount;
} TimeMachine;

void initializeTimeMachine(TimeMachine* tm) {
    tm->eventCount = 0;
}

void addTimeEvent(TimeMachine* tm, const char* event, int year) {
    if (tm->eventCount < MAX_YEARS) {
        strcpy(tm->timeline[tm->eventCount].event, event);
        tm->timeline[tm->eventCount].year = year;
        tm->eventCount++;
    } else {
        printf("Time Machine's timeline is full!\n");
    }
}

void displayTimeline(const TimeMachine* tm) {
    printf("\n--- Time Machine Timeline ---\n");
    for (int i = 0; i < tm->eventCount; i++) {
        printf("Year: %d - Event: %s\n", tm->timeline[i].year, tm->timeline[i].event);
    }
    printf("------------------------------\n");
}

void timeJump(TimeMachine* tm, int year) {
    int found = 0;
    for (int i = 0; i < tm->eventCount; i++) {
        if (tm->timeline[i].year == year) {
            printf("\n*** JUMPING TO THE YEAR %d ***\n", year);
            printf("Event: %s\n", tm->timeline[i].event);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("No events recorded for the year %d.\n", year);
    }
}

void displayMenu() {
    printf("\n--- Time Travel Simulator Menu ---\n");
    printf("1. Add a Historical Event\n");
    printf("2. View Timeline\n");
    printf("3. Time Jump to a Year\n");
    printf("4. Exit\n");
    printf("----------------------------------\n");
}

int main() {
    TimeMachine tm;
    initializeTimeMachine(&tm);

    // Adding some default events
    addTimeEvent(&tm, "The Big Bang", -10000);
    addTimeEvent(&tm, "Construction of the Great Pyramid", -2580);
    addTimeEvent(&tm, "Moon Landing", 1969);
    addTimeEvent(&tm, "AI Revolution", 2045);
    addTimeEvent(&tm, "Quantum Computing Era", 2100);

    int choice;
    int year;
    char event[100];

    while (1) {
        displayMenu();
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the event description: ");
                getchar(); // To clear newline from buffer
                fgets(event, 100, stdin);
                event[strcspn(event, "\n")] = 0; // Remove newline
                printf("Enter the year of the event: ");
                scanf("%d", &year);
                addTimeEvent(&tm, event, year);
                printf("Event added successfully!\n");
                break;

            case 2:
                displayTimeline(&tm);
                break;

            case 3:
                printf("Enter the year to jump to: ");
                scanf("%d", &year);
                timeJump(&tm, year);
                break;

            case 4:
                printf("Exiting the Time Travel Simulator. Safe travels!\n");
                return 0;

            default:
                printf("Invalid option. Please choose again.\n");
        }
    }

    return 0;
}