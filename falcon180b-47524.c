//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_RAYS 1000
#define NUM_ALIENS 100
#define PROBABILITY_THRESHOLD 0.5

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point position;
    int is_alien;
} Alien;

void init_aliens(Alien aliens[]) {
    for (int i = 0; i < NUM_ALIENS; i++) {
        aliens[i].position.x = rand() % 1000;
        aliens[i].position.y = rand() % 1000;
        aliens[i].is_alien = 1;
    }
}

int is_alien_at(Point pos, Alien aliens[]) {
    for (int i = 0; i < NUM_ALIENS; i++) {
        if (pos.x == aliens[i].position.x && pos.y == aliens[i].position.y) {
            return 1;
        }
    }
    return 0;
}

int count_aliens(Alien aliens[]) {
    int count = 0;
    for (int i = 0; i < NUM_ALIENS; i++) {
        if (aliens[i].is_alien) {
            count++;
        }
    }
    return count;
}

void print_aliens(Alien aliens[]) {
    for (int i = 0; i < NUM_ALIENS; i++) {
        if (aliens[i].is_alien) {
            printf("A");
        } else {
            printf(".");
        }
    }
}

void fire_ray(int x, int y, Alien aliens[]) {
    int hit_count = 0;
    for (int i = 0; i < NUM_RAYS; i++) {
        Point ray = { x, y };
        ray.x += i - NUM_RAYS / 2;
        if (is_alien_at(ray, aliens)) {
            hit_count++;
        }
    }
    if (hit_count >= NUM_RAYS / 2) {
        printf("Alien detected!\n");
    } else {
        printf("No aliens detected.\n");
    }
}

int main() {
    srand(time(NULL));
    Alien aliens[NUM_ALIENS];
    init_aliens(aliens);
    int x, y;
    while (1) {
        printf("Enter x and y coordinates: ");
        scanf("%d %d", &x, &y);
        fire_ray(x, y, aliens);
    }
    return 0;
}