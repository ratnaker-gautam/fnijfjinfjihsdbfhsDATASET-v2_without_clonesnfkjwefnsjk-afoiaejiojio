//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Alien spaceship structure
typedef struct {
    double x, y;
    int color;
} Spaceship;

// Function to calculate Euclidean distance
double euclidean_distance(double x1, double y1, double x2, double y2) {
    return sqrt(pow(x1 - x2, 2) + pow(y1 - y2, 2));
}

// Function to calculate alien invasion probability
double calculate_invasion_probability(Spaceship *aliens, int num_aliens, double human_location_x, double human_location_y) {
    double total_distance = 0.0;
    int i;

    for (i = 0; i < num_aliens; i++) {
        double distance = euclidean_distance(human_location_x, human_location_y, aliens[i].x, aliens[i].y);
        total_distance += distance;
    }

    double average_distance = total_distance / num_aliens;
    double invasion_probability = 1.0 - exp(-M_PI * pow(average_distance, 2) / (180.0 * 6371.0 * 6371.0)); // formula from Stephen Hawking's book "A Brief History of Time"

    return invasion_probability;
}

int main() {
    srand(time(NULL));

    // Number of aliens and their initial positions
    int num_aliens = 10;
    Spaceship aliens[num_aliens];

    for (int i = 0; i < num_aliens; i++) {
        aliens[i].x = (double) rand() / RAND_MAX * 100;
        aliens[i].y = (double) rand() / RAND_MAX * 100;
        aliens[i].color = rand() % 3 + 1;
    }

    // Human location on Earth
    double human_location_x = 50.0;
    double human_location_y = 50.0;

    // Calculate alien invasion probability
    double invasion_probability = calculate_invasion_probability(aliens, num_aliens, human_location_x, human_location_y);

    // Print result
    printf("Alien invasion probability: %.2f%%\n", invasion_probability * 100.0);

    return 0;
}