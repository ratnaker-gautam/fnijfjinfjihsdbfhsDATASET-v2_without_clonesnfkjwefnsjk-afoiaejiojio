//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define UNIVERSE_SIZE 1000000
#define DIMENSIONS 10
#define MIN_DISTANCE 10
#define MAX_DISTANCE 1000
#define MIN_POPULATION 10
#define MAX_POPULATION 1000
#define MIN_TECHNOLOGY 1
#define MAX_TECHNOLOGY 10

// define the universe as a 2D array of stars
typedef struct {
    int x;
    int y;
    int population;
    int technology;
} Star;

Star universe[UNIVERSE_SIZE];

// initialize the universe with random stars
void init_universe() {
    srand(time(NULL));
    for (int i = 0; i < UNIVERSE_SIZE; i++) {
        universe[i].x = rand() % DIMENSIONS;
        universe[i].y = rand() % DIMENSIONS;
        universe[i].population = rand() % (MAX_POPULATION - MIN_POPULATION + 1) + MIN_POPULATION;
        universe[i].technology = rand() % (MAX_TECHNOLOGY - MIN_TECHNOLOGY + 1) + MIN_TECHNOLOGY;
    }
}

// print the universe
void print_universe() {
    for (int i = 0; i < UNIVERSE_SIZE; i++) {
        printf("Star %d: (%d,%d) Population: %d Technology: %d\n", i, universe[i].x, universe[i].y, universe[i].population, universe[i].technology);
    }
}

// calculate the Euclidean distance between two stars
int euclidean_distance(Star star1, Star star2) {
    int dx = star1.x - star2.x;
    int dy = star1.y - star2.y;
    return sqrt(dx*dx + dy*dy);
}

// check if a star is within the given distance range
int is_in_range(Star star, int min_distance, int max_distance) {
    return (star.population >= MIN_POPULATION && star.population <= MAX_POPULATION &&
            star.technology >= MIN_TECHNOLOGY && star.technology <= MAX_TECHNOLOGY &&
            euclidean_distance(star, universe[0]) >= min_distance &&
            euclidean_distance(star, universe[0]) <= max_distance);
}

// simulate an alien invasion
void simulate_invasion() {
    int num_stars_invaded = 0;
    for (int i = 0; i < UNIVERSE_SIZE; i++) {
        if (is_in_range(universe[i], MIN_DISTANCE, MAX_DISTANCE) && rand() % 100 < universe[i].population) {
            printf("Star %d has been invaded!\n", i);
            num_stars_invaded++;
        }
    }
    printf("Total number of stars invaded: %d\n", num_stars_invaded);
}

// main function
int main() {
    init_universe();
    print_universe();
    simulate_invasion();
    return 0;
}