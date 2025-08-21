//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define SIZE 10000

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point position;
    double size;
    bool is_alive;
} Entity;

void calculate_probability(Entity *aliens, int count, double *p_probability) {
    double total_size = 0.0;
    int i;

    for (i = 0; i < count; ++i) {
        total_size += aliens[i].size;
    }

    *p_probability = pow(10.0, (double)count / total_size);
}

void generate_aliens(Entity *aliens, int count) {
    int i;

    for (i = 0; i < count; ++i) {
        aliens[i].position.x = (double)rand() / RAND_MAX * SIZE;
        aliens[i].position.y = (double)rand() / RAND_MAX * SIZE;
        aliens[i].size = (double)rand() / RAND_MAX * 10.0 + 5.0;
        aliens[i].is_alive = true;
    }
}

void print_aliens(Entity *aliens, int count) {
    int i;

    for (i = 0; i < count; ++i) {
        printf("Alien %d: [%.2f, %.2f], size: %.2f\n", i + 1, aliens[i].position.x, aliens[i].position.y, aliens[i].size);
    }
}

int main() {
    srand(time(NULL));

    Entity aliens[SIZE];
    int aliens_count = SIZE;
    double probability = 0.0;

    generate_aliens(aliens, aliens_count);
    calculate_probability(aliens, aliens_count, &probability);
    print_aliens(aliens, aliens_count);
    printf("\nProbability of invasion: %.2f\n", probability);

    return 0;
}