//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_HISTORY 100
#define BUFFER_SIZE 256

typedef struct {
    int year;
    int month;
    int day;
    char event[BUFFER_SIZE];
} TimeTravelEntry;

typedef struct {
    TimeTravelEntry history[MAX_HISTORY];
    int count;
} TimeMachine;

void initializeTimeMachine(TimeMachine *tm) {
    tm->count = 0;
}

void addTimeTravelEntry(TimeMachine *tm, int year, int month, int day, const char *event) {
    if (tm->count < MAX_HISTORY) {
        tm->history[tm->count].year = year;
        tm->history[tm->count].month = month;
        tm->history[tm->count].day = day;
        strncpy(tm->history[tm->count].event, event, BUFFER_SIZE - 1);
        tm->history[tm->count].event[BUFFER_SIZE - 1] = '\0'; // Ensure null termination
        tm->count++;
    } else {
        printf("Time Travel history is full! Unable to add event.\n");
    }
}

void displayTimeTravelHistory(TimeMachine *tm) {
    printf("\nTime Travel History:\n");
    if (tm->count == 0) {
        printf("No records found.\n");
        return;
    }

    for (int i = 0; i < tm->count; i++) {
        printf("%d/%d/%d - %s\n", tm->history[i].year, tm->history[i].month, tm->history[i].day, tm->history[i].event);
    }
}

void timeLeap(int *year, int *month, int *day) {
    int leapYearOffset = rand() % 100;  // Random offset in years
    int monthOffset = rand() % 12;      // Random month offset
    int dayOffset = rand() % 30;        // Random day offset

    *year += leapYearOffset;
    *month += monthOffset;
    if (*month > 12) {
        (*year)++;
        *month -= 12;
    }

    *day += dayOffset;
    if (*day > 30) {  // Simplistic approach, does not consider different month lengths
        (*month)++;
        *day -= 30;
    }

    if (*month > 12) {
        (*year)++;
        *month -= 12;
    }
}

int main() {
    TimeMachine timeMachine;
    initializeTimeMachine(&timeMachine);
    srand(time(NULL)); // Seed for random number generation

    int currentYear = 2023;
    int currentMonth = 10;
    int currentDay = 1;

    char event[BUFFER_SIZE];
    int running = 1;

    printf("Welcome to the Time Travel Simulator!\n");

    while (running) {
        printf("\nCurrent Date: %d/%d/%d\n", currentYear, currentMonth, currentDay);
        printf("Choose an action:\n");
        printf("1. Travel to a new date.\n");
        printf("2. Add a historical event.\n");
        printf("3. Show time travel history.\n");
        printf("4. Exit.\n");

        int choice;
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                timeLeap(&currentYear, &currentMonth, &currentDay);
                printf("You have traveled through time!\n");
                break;

            case 2:
                printf("Enter event description: ");
                getchar(); // Clear newline from input buffer
                fgets(event, BUFFER_SIZE, stdin);
                event[strcspn(event, "\n")] = '\0'; // Remove newline character
                addTimeTravelEntry(&timeMachine, currentYear, currentMonth, currentDay, event);
                break;

            case 3:
                displayTimeTravelHistory(&timeMachine);
                break;

            case 4:
                running = 0;
                printf("Exiting Time Travel Simulator. Safe travels!\n");
                break;

            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}