//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DESTINATIONS 5
#define MAX_LENGTH 100

typedef struct {
    char name[MAX_LENGTH];
    char description[MAX_LENGTH];
    float latitude;
    float longitude;
} Destination;

typedef struct {
    Destination destinations[MAX_DESTINATIONS];
    int count;
} Trip;

void initTrip(Trip *trip) {
    trip->count = 0;
}

void addDestination(Trip *trip, const char *name, const char *description, float lat, float lon) {
    if (trip->count < MAX_DESTINATIONS) {
        strncpy(trip->destinations[trip->count].name, name, MAX_LENGTH);
        strncpy(trip->destinations[trip->count].description, description, MAX_LENGTH);
        trip->destinations[trip->count].latitude = lat;
        trip->destinations[trip->count].longitude = lon;
        trip->count++;
    } else {
        printf("The trip is full of love already! Can't add more destinations.\n");
    }
}

void displayDestinations(const Trip *trip) {
    printf("Our Romantic Journey:\n");
    for (int i = 0; i < trip->count; i++) {
        printf("%d. %s - %s (Lat: %.2f, Lon: %.2f)\n",
            i + 1,
            trip->destinations[i].name,
            trip->destinations[i].description,
            trip->destinations[i].latitude,
            trip->destinations[i].longitude);
    }
}

void navigateToDestination(const Destination *destination) {
    printf("Navigating to: %s...\n", destination->name);
    printf("Description: %s\n", destination->description);
    printf("Ah, what a beautiful journey awaits!\n");
}

void romanticJourney(const Trip *trip) {
    for (int i = 0; i < trip->count; i++) {
        navigateToDestination(&trip->destinations[i]);
        printf("As we arrive at %s, the atmosphere is filled with love.\n", trip->destinations[i].name);
        printf("Let's take a moment to embrace this beautiful place...\n\n");
    }
}

int main() {
    Trip myTrip;
    initTrip(&myTrip);
    
    addDestination(&myTrip, "The Enchanted Rose Garden", "A tranquil garden filled with blooming roses that whisper sweet nothings.", 40.748817, -73.985428);
    addDestination(&myTrip, "Moonlit Beach", "An exquisite beach where the waves dance under the moonlight, it's perfect for a romantic stroll.", 34.052235, -118.243683);
    addDestination(&myTrip, "Whispering Pines Cabin", "A cozy cabin hidden in the pines, where warmth and love blossom around the fireplace.", 45.523064, -122.676483);
    addDestination(&myTrip, "Starlit Meadow", "A vast meadow where stars overhead twinkle like diamonds, casting a spell of tranquility.", 51.507351, -0.127758);
    addDestination(&myTrip, "Serendipity Vineyard", "A lush vineyard where love grows with every grape, perfect for sampling wines hand in hand.", 41.902782, 12.496366);
    
    displayDestinations(&myTrip);
    romanticJourney(&myTrip);
    
    printf("Our adventure comes to a close, but love’s journey is endless.\n");
    return 0;
}