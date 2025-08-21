//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Function to generate random number between min and max
int rand_range(int min, int max) {
    return (rand() % (max - min + 1)) + min;
}

// Structure to represent an alien spaceship
typedef struct {
    int x, y;
    char symbol;
} Spaceship;

// Function to print a single alien spaceship
void print_spaceship(Spaceship ship) {
    printf("%c", ship.symbol);
    printf("%d %d", ship.x, ship.y);
}

// Function to print the entire alien invasion fleet
void print_fleet(Spaceship* fleet, int size) {
    printf("\nALIEN FLEET:\n");
    for (int i = 0; i < size; i++) {
        print_spaceship(fleet[i]);
        printf(" ");
    }
    printf("\n");
}

// Function to calculate the probability of alien invasion based on the number and distribution of spaceships
double calculate_invasion_probability(Spaceship* fleet, int size) {
    double total_probability = 0;
    int total_aliens = 0;

    // Calculate the probability of invasion for each spaceship and sum them up
    for (int i = 0; i < size; i++) {
        int alien_x = fleet[i].x;
        int alien_y = fleet[i].y;

        // Probability is calculated based on the distance from Earth (0,0)
        double probability = pow(10, (1.0 * (sqrt(pow(alien_x, 2) + pow(alien_y, 2)) / 500.0)));

        total_probability += probability;
        total_aliens++;
    }

    // Average probability of invasion across the entire fleet
    return total_probability / total_aliens;
}

int main() {
    // Seed random number generator
    srand(time(NULL));

    // Define size of alien fleet and maximum number of spaceships per row
    int fleet_size = rand_range(10, 50);
    int max_spaceships_per_row = rand_range(5, 10);

    // Allocate memory for the alien fleet
    Spaceship* fleet = (Spaceship*) calloc(fleet_size, sizeof(Spaceship));

    // Position each alien spaceship randomly
    for (int i = 0; i < fleet_size; i++) {
        fleet[i].x = rand_range(-50, 50);
        fleet[i].y = rand_range(-50, 50);
        fleet[i].symbol = 'X';
    }

    // Print the alien fleet and calculate the probability of invasion
    print_fleet(fleet, fleet_size);
    double invasion_probability = calculate_invasion_probability(fleet, fleet_size);

    // Print the probability of invasion
    printf("Probability of Alien Invasion: %.2f\n", invasion_probability);

    // Free memory allocated for the alien fleet
    free(fleet);

    return 0;
}