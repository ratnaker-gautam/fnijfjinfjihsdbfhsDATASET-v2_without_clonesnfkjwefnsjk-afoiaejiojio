//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOCATIONS 10
#define NAME_LENGTH 30
#define DESC_LENGTH 100

typedef struct {
    char name[NAME_LENGTH];
    double latitude;
    double longitude;
    char description[DESC_LENGTH];
} Location;

void greeting() {
    printf("Welcome to the Romantic GPS Navigation Simulation!\n");
    printf("Where love is a journey and every destination tells a story...\n\n");
}

void displayLocation(Location loc) {
    printf("Your destination is: %s\n", loc.name);
    printf("Coordinates: (%.6f, %.6f)\n", loc.latitude, loc.longitude);
    printf("Description: %s\n\n", loc.description);
}

void initializeLocations(Location *locations) {
    strcpy(locations[0].name, "Paris - The City of Love");
    locations[0].latitude = 48.8566;
    locations[0].longitude = 2.3522;
    strcpy(locations[0].description, "A romantic getaway with the Eiffel Tower standing tall.");

    strcpy(locations[1].name, "Venice - The Floating City");
    locations[1].latitude = 45.4408;
    locations[1].longitude = 12.3155;
    strcpy(locations[1].description, "Experience a gondola ride under the beautiful sunsets.");

    strcpy(locations[2].name, "Santorini - The Island of Dreams");
    locations[2].latitude = 36.3932;
    locations[2].longitude = 25.4615;
    strcpy(locations[2].description, "Whitewashed buildings set against a stunning sunset.");

    strcpy(locations[3].name, "Rome - The Eternal City");
    locations[3].latitude = 41.9028;
    locations[3].longitude = 12.4964;
    strcpy(locations[3].description, "A journey through time as you explore ancient ruins.");

    strcpy(locations[4].name, "Kyoto - The City of Peace");
    locations[4].latitude = 35.0116;
    locations[4].longitude = 135.7681;
    strcpy(locations[4].description, "Cherry blossoms will leave you in awe as you stroll hand in hand.");
}

double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    const double R = 6371.0; // Radius of the Earth in kilometers
    double dLat = (lat2 - lat1) * (3.141592653589793 / 180.0);
    double dLon = (lon2 - lon1) * (3.141592653589793 / 180.0);
    lat1 = lat1 * (3.141592653589793 / 180.0);
    lat2 = lat2 * (3.141592653589793 / 180.0);

    double a = sin(dLat / 2) * sin(dLat / 2) +
               cos(lat1) * cos(lat2) *
               sin(dLon / 2) * sin(dLon / 2);

    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return R * c; // Distance in kilometers
}

void navigation(Location locations[], int choice) {
    Location start = {"Your Lovely Abode", 37.7749, -122.4194, "Where your love journey begins."}; // San Francisco
    double distance = calculateDistance(start.latitude, start.longitude, locations[choice].latitude, locations[choice].longitude);
    
    printf("Navigating to %s...\n", locations[choice].name);
    printf("Distance to destination: %.2f km\n", distance);
    printf("Remember, love is not about the destination, but the journey together!\n");

    displayLocation(locations[choice]);
}

int main() {
    Location locations[MAX_LOCATIONS];
    initializeLocations(locations);
    greeting();
    
    int choice;
    printf("Select a romantic destination:\n");
    for (int i = 0; i < 5; i++) {
        printf("%d. %s\n", i + 1, locations[i].name);
    }

    printf("Enter the number of your choice: ");
    scanf("%d", &choice);
    if (choice < 1 || choice > 5) {
        printf("Ah, my dear, that destination is lost in the clouds!\n");
        return 1;
    }

    navigation(locations, choice - 1);

    printf("May your love story unfold beautifully at your chosen destination!\n");
    return 0;
}