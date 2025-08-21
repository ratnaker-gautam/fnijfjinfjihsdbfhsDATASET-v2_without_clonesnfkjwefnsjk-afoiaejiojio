//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define MAX_STARS 100000
#define ALIEN_PROBABILITY 0.001

typedef struct {
    double x;
    double y;
} Star;

void calculate_probability(Star stars[MAX_STARS]);
void print_results(int num_aliens, Star aliens[num_aliens]);

int main() {
    srand(time(NULL));

    Star stars[MAX_STARS];
    int num_stars = 0;

    printf("Welcome, Human, to the C Alien Invasion Probability Calculator!\n");
    printf("We will scan the universe for potential alien civilizations and calculate\n");
    printf("the probability of an alien invasion. Prepare yourself!\n\n");

    while (num_stars < MAX_STARS) {
        double random_x = (double) rand() / RAND_MAX;
        double random_y = (double) rand() / RAND_MAX;

        stars[num_stars].x = random_x;
        stars[num_stars].y = random_y;

        num_stars++;

        if (random_x < ALIEN_PROBABILITY || random_y < ALIEN_PROBABILITY) {
            printf("Alien detected at (%lf, %lf)! Scanning for more information...\n", stars[num_stars - 1].x, stars[num_stars - 1].y);

            Star aliens[1];
            aliens[0].x = stars[num_stars - 1].x;
            aliens[0].y = stars[num_stars - 1].y;

            calculate_probability(stars);

            print_results(1, aliens);
        }
    }

    printf("Scan complete. No further alien detections. You are safe, Human.\n");

    return 0;
}

void calculate_probability(Star stars[MAX_STARS]) {
    int num_aliens = 0;

    for (int i = 0; i < MAX_STARS; i++) {
        if (stars[i].x < ALIEN_PROBABILITY || stars[i].y < ALIEN_PROBABILITY) {
            num_aliens++;
        }
    }

    double total_probability = pow(ALIEN_PROBABILITY, num_aliens);

    printf("Total probability of alien invasion: %.12lf\n", total_probability);
}

void print_results(int num_aliens, Star aliens[num_aliens]) {
    if (num_aliens > 0) {
        printf("%d alien civilization(s) detected.\n", num_aliens);

        for (int i = 0; i < num_aliens; i++) {
            printf("Alien civilization coordinates: (%lf, %lf)\n", aliens[i].x, aliens[i].y);
        }
    }
}