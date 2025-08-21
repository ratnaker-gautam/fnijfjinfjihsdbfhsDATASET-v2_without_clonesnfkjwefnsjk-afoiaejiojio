//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LOCATIONS 100
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    int x;
    int y;
} location_t;

location_t locations[MAX_LOCATIONS];
int num_locations = 0;

void add_location(char *name, int x, int y) {
    if (num_locations >= MAX_LOCATIONS) {
        printf("Error: Too many locations.\n");
        return;
    }

    strcpy(locations[num_locations].name, name);
    locations[num_locations].x = x;
    locations[num_locations].y = y;
    num_locations++;
}

void print_locations() {
    for (int i = 0; i < num_locations; i++) {
        printf("%s (%d, %d)\n", locations[i].name, locations[i].x, locations[i].y);
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Add some locations
    add_location("The Village of Willow Creek", 0, 0);
    add_location("The Forest of Shadows", 10, 10);
    add_location("The Mountains of Despair", 20, 20);
    add_location("The Castle of Darkness", 30, 30);
    add_location("The Plains of Peril", 40, 40);

    // Print the locations
    print_locations();

    // Get the current location
    int current_x = 0;
    int current_y = 0;

    // Get the destination location
    char destination_name[MAX_NAME_LENGTH];
    printf("Enter the name of your destination: ");
    scanf("%s", destination_name);

    // Find the destination location
    int destination_index = -1;
    for (int i = 0; i < num_locations; i++) {
        if (strcmp(locations[i].name, destination_name) == 0) {
            destination_index = i;
            break;
        }
    }

    // If the destination location was not found, print an error message and exit
    if (destination_index == -1) {
        printf("Error: Destination location not found.\n");
        return 1;
    }

    // Calculate the distance to the destination
    int distance_x = locations[destination_index].x - current_x;
    int distance_y = locations[destination_index].y - current_y;
    int distance = abs(distance_x) + abs(distance_y);

    // Print the distance to the destination
    printf("The distance to your destination is %d miles.\n", distance);

    // Simulate the journey
    while (current_x != locations[destination_index].x || current_y != locations[destination_index].y) {
        // Get a random direction
        int direction = rand() % 4;

        // Move in the random direction
        switch (direction) {
            case 0:
                current_x++;
                break;
            case 1:
                current_y++;
                break;
            case 2:
                current_x--;
                break;
            case 3:
                current_y--;
                break;
        }

        // Print the current location
        printf("Current location: (%d, %d)\n", current_x, current_y);
    }

    // Print the arrival message
    printf("You have arrived at your destination!\n");

    return 0;
}