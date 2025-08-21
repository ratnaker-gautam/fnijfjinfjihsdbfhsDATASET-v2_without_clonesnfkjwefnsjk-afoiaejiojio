//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TRAVELS 10
#define YEAR_START 1800
#define YEAR_END 3000

typedef struct {
    int year;
    char destination[100];
} Travel;

typedef struct {
    Travel travels[MAX_TRAVELS];
    int count;
} TimeMachine;

void initializeTimeMachine(TimeMachine *tm) {
    tm->count = 0;
}

void addTravel(TimeMachine *tm, int year, const char *destination) {
    if (tm->count < MAX_TRAVELS) {
        tm->travels[tm->count].year = year;
        snprintf(tm->travels[tm->count].destination, sizeof(tm->travels[tm->count].destination), "%s", destination);
        tm->count++;
    } else {
        printf("Max travel limit reached!\n");
    }
}

void displayTravels(const TimeMachine *tm) {
    printf("Your Time Travel History:\n");
    for (int i = 0; i < tm->count; i++) {
        printf("%d: Year %d to %s\n", i + 1, tm->travels[i].year, tm->travels[i].destination);
    }
}

void timeTravel() {
    TimeMachine tm;
    initializeTimeMachine(&tm);

    char command[256];
    int year;
    char destination[100];

    printf("Welcome to the Time Travel Simulator!\n");
    printf("You can travel between the years %d and %d.\n\n", YEAR_START, YEAR_END);
    
    while (1) {
        printf("Enter a year to travel to or 'exit' to quit: ");
        if (fgets(command, sizeof(command), stdin) == NULL) {
            break;
        }

        if (strncmp(command, "exit", 4) == 0) {
            break;
        }

        year = atoi(command);
        if (year < YEAR_START || year > YEAR_END) {
            printf("Please enter a valid year between %d and %d.\n", YEAR_START, YEAR_END);
            continue;
        }

        printf("Enter your destination for the year %d: ", year);
        fgets(destination, sizeof(destination), stdin);
        destination[strcspn(destination, "\n")] = 0;  // Remove newline character

        addTravel(&tm, year, destination);
    }

    displayTravels(&tm);
    printf("Thank you for using the Time Travel Simulator! Safe travels!\n");
}

void randomEvent(const char *destination) {
    const char *events[] = {
        "met historic figures", 
        "discovered ancient relics", 
        "witnessed a significant era",
        "experienced a natural phenomenon",
        "unraveled a time paradox"
    };
    
    srand(time(NULL));
    int eventIndex = rand() % (sizeof(events) / sizeof(events[0]));
    
    printf("In %s, you %s.\n", destination, events[eventIndex]);
}

int main() {
    timeTravel();
    return 0;
}