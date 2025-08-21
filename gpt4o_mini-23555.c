//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <time.h>

#define NUM_STREETS 50
#define MAX_LAT 90.0
#define MIN_LAT -90.0
#define MAX_LONG 180.0
#define MIN_LONG -180.0
#define MAX_CITIES 10

typedef struct {
    double latitude;
    double longitude;
} Coordinate;

typedef struct {
    Coordinate coords[NUM_STREETS];
    int street_count;
} City;

typedef struct {
    City cities[MAX_CITIES];
    int city_count;
} CyberCity;

void init_city(City *city) {
    city->street_count = rand() % NUM_STREETS + 1; // Randomize street count
    for (int i = 0; i < city->street_count; i++) {
        city->coords[i].latitude = (rand() % ((int)(MAX_LAT * 100) - (int)(MIN_LAT * 100) + 1) + (int)(MIN_LAT * 100)) / 100.0;
        city->coords[i].longitude = (rand() % ((int)(MAX_LONG * 100) - (int)(MIN_LONG * 100) + 1) + (int)(MIN_LONG * 100)) / 100.0;
    }
}

void init_cyber_city(CyberCity *cyber_city) {
    cyber_city->city_count = MAX_CITIES;
    for (int i = 0; i < cyber_city->city_count; i++) {
        init_city(&cyber_city->cities[i]);
    }
}

double distance(Coordinate a, Coordinate b) {
    double lat_distance = a.latitude - b.latitude;
    double long_distance = a.longitude - b.longitude;
    return sqrt(lat_distance * lat_distance + long_distance * long_distance);
}

void print_city(City *city) {
    printf("City Streets:\n");
    for (int i = 0; i < city->street_count; i++) {
        printf("Street %d: Latitude %.2f, Longitude %.2f\n", i + 1, city->coords[i].latitude, city->coords[i].longitude);
    }
}

void print_cyber_city(CyberCity *cyber_city) {
    printf("Cyber City Overview:\n");
    for (int i = 0; i < cyber_city->city_count; i++) {
        printf("City %d:\n", i + 1);
        print_city(&cyber_city->cities[i]);
    }
}

// Check if a point is inside the bounds of a city defined by two coordinates
bool is_inside_bounds(Coordinate point, City *city) {
    for (int i = 0; i < city->street_count; i++) {
        if (fabs(point.latitude - city->coords[i].latitude) < 0.1 &&
            fabs(point.longitude - city->coords[i].longitude) < 0.1) {
            return true; // Point is within a close distance from any street
        }
    }
    return false;
}

int main() {
    srand(time(NULL)); // Seed random number generator
    CyberCity cyber_city;
    init_cyber_city(&cyber_city);
    print_cyber_city(&cyber_city);

    // Simulate a player's position in the cyber city
    Coordinate player_pos = { .latitude = 34.56, .longitude = -117.12 };
    printf("\nPlayer Position: Latitude %.2f, Longitude %.2f\n", player_pos.latitude, player_pos.longitude);

    // Check each city to see if the player is within street bounds
    for (int i = 0; i < cyber_city.city_count; i++) {
        if (is_inside_bounds(player_pos, &cyber_city.cities[i])) {
            printf("Player is on the streets of City %d.\n", i + 1);
        }
    }

    // Calculate distances between the first street of the first city and every other street
    City *first_city = &cyber_city.cities[0];
    for (int i = 1; i < first_city->street_count; i++) {
        double dist = distance(first_city->coords[0], first_city->coords[i]);
        printf("Distance from Street 1 to Street %d: %.2f units\n", i + 1, dist);
    }

    return 0;
}