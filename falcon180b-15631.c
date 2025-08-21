//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 10
#define EVENT_RADIUS 5
#define EARTH_RADIUS 6371
#define EARTH_CIRCUMFERENCE 40075

// Function to calculate distance between two points on Earth
double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    double dLat = lat2 - lat1;
    double dLon = lon2 - lon1;
    double a = sin(dLat / 2) * sin(dLat / 2) + cos(lat1) * cos(lat2) * sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    double distance = EARTH_CIRCUMFERENCE * c; // Distance in kilometers
    return distance;
}

// Function to determine if an event is within a certain radius of a location
int isEventInRange(double lat, double lon, double eventLat, double eventLon, double radius) {
    double distance = calculateDistance(lat, lon, eventLat, eventLon);
    if (distance <= radius) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    srand(time(NULL));
    int numEvents = rand() % MAX_EVENTS + 1; // Generate random number of events
    double eventLatitudes[MAX_EVENTS];
    double eventLongitudes[MAX_EVENTS];
    for (int i = 0; i < numEvents; i++) {
        eventLatitudes[i] = rand() % 90 + 1; // Generate random latitude between 1 and 90 degrees
        eventLongitudes[i] = rand() % 180 + 1; // Generate random longitude between 1 and 180 degrees
    }
    double userLat = rand() % 90 + 1; // Generate random latitude for user
    double userLon = rand() % 180 + 1; // Generate random longitude for user
    int numEventsInRange = 0;
    for (int i = 0; i < numEvents; i++) {
        if (isEventInRange(userLat, userLon, eventLatitudes[i], eventLongitudes[i], EVENT_RADIUS)) {
            numEventsInRange++;
        }
    }
    double probability = (double)numEventsInRange / numEvents;
    printf("The probability of an alien invasion in your area is %.2f%%\n", probability * 100);
    return 0;
}