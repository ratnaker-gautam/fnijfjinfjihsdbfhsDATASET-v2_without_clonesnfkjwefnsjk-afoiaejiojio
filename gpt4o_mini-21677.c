//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 1000 // Maximum number of events to simulate

typedef struct {
    char *eventName;
    double probability; // Probability of alien invasion during this event
} AlienEvent;

// Function to calculate the probability of an alien invasion
double calculateInvasionProbability(AlienEvent events[], int count) {
    double totalProbability = 0.0;
    for (int i = 0; i < count; i++) {
        totalProbability += events[i].probability;
    }
    return totalProbability / count; // Average probability
}

// Function to simulate events and assess the outcome
void simulateEvents(AlienEvent events[], int count) {
    srand(time(0)); // Seed for random number generation
    for (int i = 0; i < count; i++) {
        events[i].probability = (double)(rand() % 100 + 1) / 100.0; // Random probability between 0 and 1
    }
}

// Function to display the event data
void displayEvents(AlienEvent events[], int count) {
    printf("\nEvent Summary:\n");
    printf("-------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("Event: %s - Probability of Invasion: %.2f%%\n", events[i].eventName, events[i].probability * 100);
    }
    printf("-------------------------\n");
}

int main() {
    AlienEvent events[MAX_EVENTS];
    
    // Initialize event names
    events[0].eventName = "Meteor Shower";
    events[1].eventName = "Solar Flare";
    events[2].eventName = "Comet Flyby";
    events[3].eventName = "UFO Sighting";
    events[4].eventName = "Mass Panic";
    
    // Set number of events to simulate
    int eventCount = 5;
    
    // Simulate events
    simulateEvents(events, eventCount);

    // Display the events
    displayEvents(events, eventCount);

    // Calculate and display average probability of alien invasion
    double averageProbability = calculateInvasionProbability(events, eventCount);
    printf("Average Probability of Alien Invasion: %.2f%%\n", averageProbability * 100);
    
    // Exit message
    printf("Remember to stay vigilant! The truth is out there!\n");
    
    return 0;
}