//Falcon2-11B DATASET v1.0 Category: GPS Navigation Simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STATIONS 100
#define MAX_COORDINATES 10
#define MAX_DESTINATION 10

// Global variables
int stations[MAX_STATIONS];
int coordinates[MAX_COORDINATES];
int destination[MAX_DESTINATION];
int current_station;
int current_coordinate;
int current_destination;

// Function prototypes
void initialize_stations(int num_stations);
void initialize_coordinates(int num_coordinates);
void initialize_destination(int num_destinations);
void find_nearest_station();
void find_nearest_coordinate();
void find_nearest_destination();
void navigate_to_station();
void navigate_to_coordinate();
void navigate_to_destination();
void print_current_status();
void print_navigation_options();

// Main function
int main() {
    srand(time(NULL));

    initialize_stations(MAX_STATIONS);
    initialize_coordinates(MAX_COORDINATES);
    initialize_destination(MAX_DESTINATION);

    // Simulate user input
    print_navigation_options();
    printf("Enter your choice: ");
    int choice = getchar();

    while (choice!= EOF) {
        switch (choice) {
            case 1:
                find_nearest_station();
                break;
            case 2:
                find_nearest_coordinate();
                break;
            case 3:
                find_nearest_destination();
                break;
            case 4:
                navigate_to_station();
                break;
            case 5:
                navigate_to_coordinate();
                break;
            case 6:
                navigate_to_destination();
                break;
            default:
                printf("Invalid choice.\n");
                break;
        }

        printf("\n");
        print_current_status();
        print_navigation_options();
        printf("Enter your choice: ");
        choice = getchar();
    }

    return 0;
}

// Function definitions
void initialize_stations(int num_stations) {
    srand(time(NULL));

    for (int i = 0; i < num_stations; i++) {
        stations[i] = rand() % MAX_STATIONS;
    }
}

void initialize_coordinates(int num_coordinates) {
    srand(time(NULL));

    for (int i = 0; i < num_coordinates; i++) {
        coordinates[i] = rand() % MAX_COORDINATES;
    }
}

void initialize_destination(int num_destinations) {
    srand(time(NULL));

    for (int i = 0; i < num_destinations; i++) {
        destination[i] = rand() % MAX_DESTINATION;
    }
}

void find_nearest_station() {
    int min_distance = MAX_STATIONS;
    int nearest_station = -1;

    for (int i = 0; i < MAX_STATIONS; i++) {
        int distance = abs(stations[i] - current_station);
        if (distance < min_distance) {
            min_distance = distance;
            nearest_station = i;
        }
    }

    current_station = nearest_station;
}

void find_nearest_coordinate() {
    int min_distance = MAX_COORDINATES;
    int nearest_coordinate = -1;

    for (int i = 0; i < MAX_COORDINATES; i++) {
        int distance = abs(coordinates[i] - current_coordinate);
        if (distance < min_distance) {
            min_distance = distance;
            nearest_coordinate = i;
        }
    }

    current_coordinate = nearest_coordinate;
}

void find_nearest_destination() {
    int min_distance = MAX_DESTINATION;
    int nearest_destination = -1;

    for (int i = 0; i < MAX_DESTINATION; i++) {
        int distance = abs(destination[i] - current_destination);
        if (distance < min_distance) {
            min_distance = distance;
            nearest_destination = i;
        }
    }

    current_destination = nearest_destination;
}

void navigate_to_station() {
    printf("Navigating to station %d.\n", current_station);
}

void navigate_to_coordinate() {
    printf("Navigating to coordinate %d.\n", current_coordinate);
}

void navigate_to_destination() {
    printf("Navigating to destination %d.\n", current_destination);
}

void print_current_status() {
    printf("Current station: %d\n", current_station);
    printf("Current coordinate: %d\n", current_coordinate);
    printf("Current destination: %d\n", current_destination);
}

void print_navigation_options() {
    printf("1. Find nearest station\n");
    printf("2. Find nearest coordinate\n");
    printf("3. Find nearest destination\n");
    printf("4. Navigate to station\n");
    printf("5. Navigate to coordinate\n");
    printf("6. Navigate to destination\n");
}