//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_CITIES 100
#define MAX_DISTANCE 500.0
#define AVG_UFO_SPEED 300.0 // km/h
#define MAX_UFO_COUNT 10

typedef struct {
    char name[30];
    double latitude;
    double longitude;
    int population;
} City;

typedef struct {
    City cities[MAX_CITIES];
    int cityCount;
} CityDatabase;

void initializeCityDatabase(CityDatabase *db) {
    db->cityCount = 5;
    
    // Sample cities with hypothetical data
    snprintf(db->cities[0].name, sizeof(db->cities[0].name), "New York");
    db->cities[0].latitude = 40.7128;
    db->cities[0].longitude = -74.0060;
    db->cities[0].population = 8175133;

    snprintf(db->cities[1].name, sizeof(db->cities[1].name), "Los Angeles");
    db->cities[1].latitude = 34.0522;
    db->cities[1].longitude = -118.2437;
    db->cities[1].population = 3792621;

    snprintf(db->cities[2].name, sizeof(db->cities[2].name), "Chicago");
    db->cities[2].latitude = 41.8781;
    db->cities[2].longitude = -87.6298;
    db->cities[2].population = 2695598;

    snprintf(db->cities[3].name, sizeof(db->cities[3].name), "Houston");
    db->cities[3].latitude = 29.7604;
    db->cities[3].longitude = -95.3698;
    db->cities[3].population = 2320268;

    snprintf(db->cities[4].name, sizeof(db->cities[4].name), "Phoenix");
    db->cities[4].latitude = 33.4484;
    db->cities[4].longitude = -112.0740;
    db->cities[4].population = 1660272;
}

double haversineDistance(double lat1, double lon1, double lat2, double lon2) {
    const double R = 6371.0; // Radius of the Earth in km
    double dLat = (lat2 - lat1) * M_PI / 180.0;
    double dLon = (lon2 - lon1) * M_PI / 180.0;
    
    double a = sin(dLat / 2) * sin(dLat / 2) +
               cos(lat1 * M_PI / 180.0) * cos(lat2 * M_PI / 180.0) *
               sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    
    return R * c; // Distance in km
}

double calculateInvasionProbability(int population, double distance) {
    double baseProbability = 0.001; // Base probability of invasion
    double probability = baseProbability * (population / 1000000.0) * exp(-0.01 * distance);
    
    if (probability > 1.0) {
        probability = 1.0; // Cap maximum probability at 100%
    }
    
    return probability;
}

void simulateInvasion(CityDatabase *db) {
    srand(time(NULL));
    int ufoCount = rand() % MAX_UFO_COUNT + 1; // Random number of UFOs
    printf("Number of UFOs detected: %d\n", ufoCount);

    for (int i = 0; i < db->cityCount; i++) {
        City city = db->cities[i];
        printf("Analyzing invasion probability for %s...\n", city.name);
        
        double distance = (rand() % (int)(MAX_DISTANCE + 1)); // Random distance in km
        printf("Distance from UFO to city: %.2f km\n", distance);

        double probability = calculateInvasionProbability(city.population, distance);
        printf("Invasion probability for %s: %.2f%%\n", city.name, probability * 100.0);
    }
}

int main() {
    CityDatabase db;
    initializeCityDatabase(&db);
    simulateInvasion(&db);

    return 0;
}