//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_YEARS 100
#define TIME_TRAVEL_LIMIT 50

typedef struct {
    int year;
    char events[100];
} Year;

typedef struct {
    Year timeline[MAX_YEARS];
    int current_year_index;
} TimeMachine;

void initializeTimeMachine(TimeMachine *tm) {
    tm->current_year_index = 0;
    for (int i = 0; i < MAX_YEARS; i++) {
        tm->timeline[i].year = 2023 - i; // Starting from current year
        snprintf(tm->timeline[i].events, sizeof(tm->timeline[i].events), "No significant events.");
    }
}

void displayCurrentYear(TimeMachine *tm) {
    printf("You are in the year: %d\n", tm->timeline[tm->current_year_index].year);
    printf("Significant event: %s\n\n", tm->timeline[tm->current_year_index].events);
}

void travelForward(TimeMachine *tm, int years) {
    if (tm->current_year_index - years < MAX_YEARS && tm->current_year_index - years >= 0) {
        tm->current_year_index -= years;
        printf("Traveling forward to year: %d\n\n", tm->timeline[tm->current_year_index].year);
    } else {
        printf("You cannot travel that far into the future!\n\n");
    }
}

void travelBackward(TimeMachine *tm, int years) {
    if (tm->current_year_index + years < MAX_YEARS) {
        tm->current_year_index += years;
        printf("Traveling backward to year: %d\n\n", tm->timeline[tm->current_year_index].year);
    } else {
        printf("You cannot travel that far into the past!\n\n");
    }
}

void setSignificantEvent(TimeMachine *tm, const char *event) {
    strncpy(tm->timeline[tm->current_year_index].events, event, sizeof(tm->timeline[tm->current_year_index].events) - 1);
    tm->timeline[tm->current_year_index].events[sizeof(tm->timeline[tm->current_year_index].events) - 1] = '\0';
    printf("Significant event for year %d set to: %s\n\n", tm->timeline[tm->current_year_index].year, event);
}

void printTimeline(TimeMachine *tm) {
    printf("Complete Timeline:\n");
    for (int i = 0; i <= tm->current_year_index; i++) {
        printf("Year: %d, Event: %s\n", tm->timeline[i].year, tm->timeline[i].events);
    }
    printf("\n");
}

int main() {
    TimeMachine tm;
    initializeTimeMachine(&tm);
    
    int choice, years;
    char event[100];

    while (1) {
        displayCurrentYear(&tm);
        printf("1. Travel Forward in Time\n");
        printf("2. Travel Backward in Time\n");
        printf("3. Set Significant Event\n");
        printf("4. Print Timeline\n");
        printf("5. Exit Program\n");
        printf("Enter your choice (1-5): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("How many years forward would you like to travel? ");
                scanf("%d", &years);
                travelForward(&tm, years);
                break;
            case 2:
                printf("How many years backward would you like to travel? ");
                scanf("%d", &years);
                travelBackward(&tm, years);
                break;
            case 3:
                printf("Enter the significant event for year %d: ", tm.timeline[tm.current_year_index].year);
                getchar(); // Consume newline
                fgets(event, sizeof(event), stdin);
                event[strcspn(event, "\n")] = 0; // Remove newline
                setSignificantEvent(&tm, event);
                break;
            case 4:
                printTimeline(&tm);
                break;
            case 5:
                printf("Exiting program...\n");
                exit(0);
            default:
                printf("Invalid choice! Please enter a number between 1 and 5.\n\n");
        }
    }

    return 0;
}