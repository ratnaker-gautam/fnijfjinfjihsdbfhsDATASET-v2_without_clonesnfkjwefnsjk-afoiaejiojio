//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: futuristic
// Embark on a Time Odyssey with our C Time Travel Simulator!

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants for our temporal adventures
#define MAX_TIME_TRAVELS 5
#define MIN_TIME_OFFSET -100
#define MAX_TIME_OFFSET 100

// Our time-bending spacecraft
struct TimeShip {
    int currentYear;
    int timeOffset;
};

// Initialize our time-traveling adventure
void initializeTimeShip(struct TimeShip *ship) {
    srand(time(NULL));
    ship->currentYear = 2023;
    ship->timeOffset = 0;
}

// Generate a random time offset
int generateTimeOffset() {
    return (rand() % (MAX_TIME_OFFSET - MIN_TIME_OFFSET + 1)) + MIN_TIME_OFFSET;
}

// Engage the time-warp engine!
void timeTravel(struct TimeShip *ship, int timeOffset) {
    printf("Warping through the annals of time...\n");
    ship->timeOffset += timeOffset;
    ship->currentYear += ship->timeOffset;
}

// Display the temporal coordinates
void displayTime(struct TimeShip *ship) {
    printf("Current Temporal Coordinates:\n");
    printf("Year: %d\n", ship->currentYear);
    printf("Time Offset: %d years\n", ship->timeOffset);
}

// Execute our time-bending odyssey
int main() {
    // Instantiate our time-bending spacecraft
    struct TimeShip enterprise;
    initializeTimeShip(&enterprise);

    // Let's embark on our temporal adventures!
    for (int i = 0; i < MAX_TIME_TRAVELS; i++) {
        int timeOffset = generateTimeOffset();
        timeTravel(&enterprise, timeOffset);
        displayTime(&enterprise);
        printf("\n");
    }

    // Safely return to the present
    timeTravel(&enterprise, -enterprise.timeOffset);
    displayTime(&enterprise);

    return 0;
}