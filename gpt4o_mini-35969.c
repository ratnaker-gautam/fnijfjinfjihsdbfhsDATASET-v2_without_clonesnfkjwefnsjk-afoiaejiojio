//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_YEARS 5000
#define MAX_TIME_TRAVELS 100

typedef struct {
    int year;
    char event[100];
} TimeTravelRecord;

typedef struct {
    int currentYear;
    TimeTravelRecord travels[MAX_TIME_TRAVELS];
    int travelCount;
} TimeMachine;

void initializeTimeMachine(TimeMachine *tm) {
    tm->currentYear = 2023; // Set default current year
    tm->travelCount = 0; // Initialize travel count
}

void travelToYear(TimeMachine *tm, int year, const char *event) {
    if (tm->travelCount < MAX_TIME_TRAVELS) {
        tm->travels[tm->travelCount].year = year;
        snprintf(tm->travels[tm->travelCount].event, sizeof(tm->travels[tm->travelCount].event), "%s", event);
        tm->currentYear = year;
        tm->travelCount++;
        printf("Traveled to year %d: %s\n", year, event);
    } else {
        printf("Travel limit reached. Can't record more travels.\n");
    }
}

void travelBackToNow(TimeMachine *tm) {
    printf("Returning to current year: 2023.\n");
    tm->currentYear = 2023;
}

void displayTravelRecords(const TimeMachine *tm) {
    printf("\nTime Travel Records:\n");
    for (int i = 0; i < tm->travelCount; i++) {
        printf("Year: %d, Event: %s\n", tm->travels[i].year, tm->travels[i].event);
    }
}

int randomYear() {
    return rand() % MAX_YEARS + 1; // Random year from 1 to MAX_YEARS
}

const char* randomEvent() {
    const char *events[] = {
        "Sighting of a dinosaur!",
        "Witnessing the signing of the Declaration of Independence.",
        "Experience the first moon landing.",
        "Visit a medieval festival.",
        "Discovering the secrets of the ancient pyramids.",
        "Meeting a famous historical figure.",
        "Witnessing the end of the world... or just a regular day!",
        "Stumble upon a time traveler!",
        "Join a revolution!",
        "Learn ancient wisdom from a sage."
    };
    return events[rand() % (sizeof(events) / sizeof(events[0]))];
}

int main() {
    srand(time(NULL)); // Seed random number generator
    TimeMachine tm;
    initializeTimeMachine(&tm);

    printf("Welcome to the Time Travel Simulator!\n");

    for (int i = 0; i < 5; i++) { // Simulate five time travels
        int year = randomYear();
        travelToYear(&tm, year, randomEvent());
    }

    displayTravelRecords(&tm);

    travelBackToNow(&tm);
    displayTravelRecords(&tm);

    printf("All time travels have been simulated successfully!\n");
    return 0;
}