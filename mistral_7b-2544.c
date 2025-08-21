//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ALIENS 100
#define MIN_UFO_SIZE 10
#define MAX_UFO_SIZE 50

typedef struct {
    int x;
    int y;
} Coordinate;

typedef struct {
    int width;
    int height;
    Coordinate position;
} UFO;

void generate_random_position(UFO *ufo) {
    ufo->position.x = rand() % 100;
    ufo->position.y = rand() % 50;
}

void print_ufo(UFO ufo) {
    int i, j;
    printf("UFO of size %d found at (%d, %d)\n", ufo.width, ufo.position.x, ufo.position.y);
    for (i = 0; i < ufo.height; i++) {
        for (j = 0; j < ufo.width; j++) {
            putchar('*');
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    UFO ufo;
    generate_random_position(&ufo);
    int ufo_size = rand() % (MAX_UFO_SIZE - MIN_UFO_SIZE + 1) + MIN_UFO_SIZE;
    ufo.width = ufo.height = ufo_size;
    print_ufo(ufo);

    // Configure the probability of alien invasion based on ufo size
    float invasion_probability = (float) ufo_size / 100.0;

    if (rand() / (RAND_MAX + 1.0) < invasion_probability) {
        printf("Alien invasion detected!\n");
    } else {
        printf("No alien invasion detected this time.\n");
    }

    return 0;
}