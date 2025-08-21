//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ALIEN_SPEED_FACTOR 10
#define EARTH_SIZE 12756
#define ALIEN_DETECTED_DISTANCE 50
#define NUM_ALIENS 10

typedef struct {
    double x, y, z;
} alien_t;

void generate_aliens(alien_t aliens[NUM_ALIENS]) {
    for (int i = 0; i < NUM_ALIENS; ++i) {
        aliens[i].x = rand() % (EARTH_SIZE * 2) - EARTH_SIZE;
        aliens[i].y = rand() % EARTH_SIZE;
        aliens[i].z = 0.0;
        aliens[i].z += (double) rand() / RAND_MAX * ALIEN_SPEED_FACTOR;
    }
}

void print_aliens(const alien_t *aliens, int count) {
    printf("ALIENS APPROACHING EARTH!\n");
    for (int i = 0; i < count; ++i) {
        printf("\nAlien %d:\n", i + 1);
        printf("Position: (%.2f, %.2f, %.2f)\n", aliens[i].x, aliens[i].y, aliens[i].z);
    }
}

int main() {
    srand(time(NULL));

    alien_t aliens[NUM_ALIENS];

    generate_aliens(aliens);

    for (int i = 0; i < NUM_ALIENS; ++i) {
        if (aliens[i].z < ALIEN_DETECTED_DISTANCE) {
            printf("\nSHOCK AND HORROR!\n");
            printf("Alien %d is detected and heading towards Earth!\n", i + 1);
            print_aliens(aliens, NUM_ALIENS);
            return 1;
        }
    }

    printf("\nNo aliens detected within the detected distance.\n");

    return 0;
}