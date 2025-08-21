//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define MAX_TIME_TRAVELERS 100
#define MAX_TIME_PERIODS 100

// Data structures
typedef struct {
    int id;
    char name[50];
    time_t birthdate;
    time_t deathdate;
} TimeTraveler;

typedef struct {
    int id;
    char name[50];
    time_t startdate;
    time_t enddate;
} TimePeriod;

// Global variables
TimeTraveler timeTravelers[MAX_TIME_TRAVELERS];
TimePeriod timePeriods[MAX_TIME_PERIODS];
int numTimeTravelers = 0;
int numTimePeriods = 0;

// Function prototypes
void addTimeTraveler(TimeTraveler timeTraveler);
void addTimePeriod(TimePeriod timePeriod);
void printTimeTravelers();
void printTimePeriods();
void simulateTimeTravel();

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Add some time travelers
    addTimeTraveler((TimeTraveler) {1, "John Smith", 1980, 2060});
    addTimeTraveler((TimeTraveler) {2, "Jane Doe", 1990, 2070});
    addTimeTraveler((TimeTraveler) {3, "Michael Jones", 2000, 2080});

    // Add some time periods
    addTimePeriod((TimePeriod) {1, "The Roaring Twenties", 1920, 1929});
    addTimePeriod((TimePeriod) {2, "The Great Depression", 1930, 1939});
    addTimePeriod((TimePeriod) {3, "World War II", 1940, 1945});

    // Print the time travelers
    printTimeTravelers();

    // Print the time periods
    printTimePeriods();

    // Simulate time travel
    simulateTimeTravel();

    return 0;
}

// Add a time traveler
void addTimeTraveler(TimeTraveler timeTraveler) {
    timeTravelers[numTimeTravelers++] = timeTraveler;
}

// Add a time period
void addTimePeriod(TimePeriod timePeriod) {
    timePeriods[numTimePeriods++] = timePeriod;
}

// Print the time travelers
void printTimeTravelers() {
    printf("Time Travelers:\n");
    for (int i = 0; i < numTimeTravelers; i++) {
        printf("%d: %s (%d-%d)\n", timeTravelers[i].id, timeTravelers[i].name, timeTravelers[i].birthdate, timeTravelers[i].deathdate);
    }
}

// Print the time periods
void printTimePeriods() {
    printf("Time Periods:\n");
    for (int i = 0; i < numTimePeriods; i++) {
        printf("%d: %s (%d-%d)\n", timePeriods[i].id, timePeriods[i].name, timePeriods[i].startdate, timePeriods[i].enddate);
    }
}

// Simulate time travel
void simulateTimeTravel() {
    // Get a random time traveler
    int timeTravelerIndex = rand() % numTimeTravelers;
    TimeTraveler timeTraveler = timeTravelers[timeTravelerIndex];

    // Get a random time period
    int timePeriodIndex = rand() % numTimePeriods;
    TimePeriod timePeriod = timePeriods[timePeriodIndex];

    // Check if the time traveler can travel to the time period
    if (timeTraveler.birthdate > timePeriod.startdate || timeTraveler.deathdate < timePeriod.enddate) {
        printf("Time traveler %s cannot travel to time period %s\n", timeTraveler.name, timePeriod.name);
        return;
    }

    // Send the time traveler to the time period
    printf("Time traveler %s has traveled to time period %s\n", timeTraveler.name, timePeriod.name);
}