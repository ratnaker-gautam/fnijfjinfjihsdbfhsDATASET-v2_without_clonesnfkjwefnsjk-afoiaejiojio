//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Structure to hold information about an event.
typedef struct {
    char description[256];
    double likelihood;  // Probability of alien invasion for this event
} Event;

// Function prototypes
void calculateProbability(Event events[], int size);
void displayResults(Event events[], int size);
void addEvent(Event *event, const char *desc, double prob);

int main() {
    // Sherlock Holmes would appreciate a systematic approach to the mysteries of the universe.
    printf("Welcome to the Alien Invasion Probability Calculator!\n");
    printf("In the spirit of deduction, allow us to analyze various events that may contribute to this cosmic phenomenon.\n\n");

    // Defining the events
    Event events[10];
    int eventCount = 0;

    addEvent(&events[eventCount++], "Unusual green light seen in the sky", 0.30);
    addEvent(&events[eventCount++], "Mass sightings in multiple countries", 0.50);
    addEvent(&events[eventCount++], "Unidentified flying objects reported", 0.75);
    addEvent(&events[eventCount++], "Increased radio interference", 0.20);
    addEvent(&events[eventCount++], "Mysterious crop circles found", 0.15);
    addEvent(&events[eventCount++], "Government secrecy about the phenomenon", 0.40);
    addEvent(&events[eventCount++], "Disappearance of several notable scientists", 0.10);
    addEvent(&events[eventCount++], "Extra-terrestrial communication signals detected", 0.85);

    // Provide a thorough investigation of alien probability
    calculateProbability(events, eventCount);
    displayResults(events, eventCount);
    
    return 0;
}

// Function to calculate the combined probability of an alien invasion based on events
void calculateProbability(Event events[], int size) {
    double combinedProbability = 1.0; // Start with the certainty that nothing will happen

    for (int i = 0; i < size; i++) {
        combinedProbability *= (1 - events[i].likelihood); // Calculate the complement probability
    }

    combinedProbability = 1 - combinedProbability; // Overall probability of at least one event occurring
    printf("\nThe calculated probability of an alien invasion is: %.2f%%\n", combinedProbability * 100);
}

// Function to display the results of each event
void displayResults(Event events[], int size) {
    printf("\n--- Detailed Investigation Results of the Events ---\n");
    for (int i = 0; i < size; i++) {
        printf("Event: %s\n", events[i].description);
        printf("Probability of this event leading to alien invasion: %.2f%%\n\n", events[i].likelihood * 100);
    }
}

// Helper function to add a new event
void addEvent(Event *event, const char *desc, double prob) {
    strncpy(event->description, desc, sizeof(event->description) - 1);
    event->description[sizeof(event->description) - 1] = '\0'; // Ensure null termination
    event->likelihood = prob;
}