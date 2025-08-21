//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CITIES 10
#define MAX_ROUTE_LENGTH 1000

typedef struct {
    int x;
    int y;
} City;

typedef struct {
    int start_city;
    int end_city;
    double distance;
} Route;

City cities[NUM_CITIES];
Route routes[NUM_CITIES * NUM_CITIES];

// Function to calculate the distance between two cities
double calculate_distance(int start_city, int end_city) {
    double dx = cities[end_city].x - cities[start_city].x;
    double dy = cities[end_city].y - cities[start_city].y;
    double distance = sqrt(dx * dx + dy * dy);
    return distance;
}

// Function to generate random coordinates for cities
void generate_cities() {
    srand(time(NULL));
    for (int i = 0; i < NUM_CITIES; i++) {
        cities[i].x = rand() % 1000;
        cities[i].y = rand() % 1000;
    }
}

// Function to generate routes between cities
void generate_routes() {
    for (int i = 0; i < NUM_CITIES; i++) {
        for (int j = i + 1; j < NUM_CITIES; j++) {
            routes[i * NUM_CITIES + j].start_city = i;
            routes[i * NUM_CITIES + j].end_city = j;
            routes[i * NUM_CITIES + j].distance = calculate_distance(i, j);
        }
    }
}

// Function to print the city coordinates
void print_cities() {
    printf("City coordinates:\n");
    for (int i = 0; i < NUM_CITIES; i++) {
        printf("City %d: (%d, %d)\n", i + 1, cities[i].x, cities[i].y);
    }
}

// Function to print the routes
void print_routes() {
    printf("\nRoutes:\n");
    for (int i = 0; i < NUM_CITIES * NUM_CITIES; i++) {
        printf("Route %d: %d -> %d, distance: %.2f\n", i + 1, routes[i].start_city + 1, routes[i].end_city + 1, routes[i].distance);
    }
}

int main() {
    generate_cities();
    generate_routes();
    print_cities();
    print_routes();

    return 0;
}