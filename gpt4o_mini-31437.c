//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DESTINATIONS 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float latitude;
    float longitude;
} Location;

typedef struct {
    Location destination[MAX_DESTINATIONS];
    int count;
} GPSNavigator;

void initNavigator(GPSNavigator* navigator) {
    navigator->count = 0;
}

void addLocation(GPSNavigator* navigator, const char* name, float latitude, float longitude) {
    if (navigator->count < MAX_DESTINATIONS) {
        strcpy(navigator->destination[navigator->count].name, name);
        navigator->destination[navigator->count].latitude = latitude;
        navigator->destination[navigator->count].longitude = longitude;
        navigator->count++;
    } else {
        printf("Alas! Could add no more locations.\n");
    }
}

void printLocations(GPSNavigator* navigator) {
    printf("\nIn fair Verona, let us see the places:\n");
    for (int i = 0; i < navigator->count; i++) {
        printf("%d: %s (Lat: %.2f, Long: %.2f)\n", 
               i + 1, navigator->destination[i].name, 
               navigator->destination[i].latitude, 
               navigator->destination[i].longitude);
    }
}

// A function to simulate calculating distance between two locations
float calculateDistance(float lat1, float lon1, float lat2, float lon2) {
    return abs(lat1 - lat2) + abs(lon1 - lon2); // simple manhattan distance for simplicity
}

void findJourney(GPSNavigator* navigator, const char* from, const char* to) {
    int startIndex = -1, endIndex = -1;

    for (int i = 0; i < navigator->count; i++) {
        if (strcmp(navigator->destination[i].name, from) == 0) {
            startIndex = i;
        }
        if (strcmp(navigator->destination[i].name, to) == 0) {
            endIndex = i;
        }
    }

    if (startIndex == -1 || endIndex == -1) {
        printf("Alas, one of the locations is not found! In this feud of fate!\n");
    } else {
        printf("Routing from %s to %s:\n", from, to);
        float distance = calculateDistance(
            navigator->destination[startIndex].latitude,
            navigator->destination[startIndex].longitude,
            navigator->destination[endIndex].latitude,
            navigator->destination[endIndex].longitude
        );
        printf("The distance between you is a weary %.2f units.\n", distance);
    }
}

int main() {
    GPSNavigator navigator;
    initNavigator(&navigator);

    addLocation(&navigator, "Juliet's Balcony", 45.4372, 10.9916);
    addLocation(&navigator, "Romeo's House", 45.4333, 10.9880);
    addLocation(&navigator, "Capulet's Garden", 45.4370, 10.9923);
    addLocation(&navigator, "Montague's Tomb", 45.4380, 10.9931);

    printLocations(&navigator);

    char from[MAX_NAME_LENGTH], to[MAX_NAME_LENGTH];
    printf("\nOh, dear traveler! Where dost thou wish to start? ");
    fgets(from, MAX_NAME_LENGTH, stdin);
    from[strcspn(from, "\n")] = 0; // Remove the newline character

    printf("And wherefore would you like to go? ");
    fgets(to, MAX_NAME_LENGTH, stdin);
    to[strcspn(to, "\n")] = 0; // Remove the newline character

    findJourney(&navigator, from, to);

    printf("\nMay the stars guide thee safely, dear lovers!\n");
    return 0;
}