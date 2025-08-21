//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_ALIENS 1000
#define MAX_YEARS 100

struct alien {
    int x;
    int y;
    int z;
    int speed;
    int direction;
    int distance;
};

void generate_alien(struct alien *a) {
    a->x = rand() % 1000;
    a->y = rand() % 1000;
    a->z = rand() % 1000;
    a->speed = rand() % 101;
    a->direction = rand() % 360;
    a->distance = sqrt(pow(a->x - 500, 2) + pow(a->y - 500, 2) + pow(a->z - 500, 2));
}

void print_alien(struct alien a) {
    printf("Alien at (%d, %d, %d) with speed %d and distance %d\n", a.x, a.y, a.z, a.speed, a.distance);
}

int main() {
    srand(time(NULL));
    struct alien aliens[MAX_ALIENS];
    int num_aliens = 0;
    int num_years = 0;

    while (num_aliens < MAX_ALIENS && num_years < MAX_YEARS) {
        struct alien a;
        generate_alien(&a);
        for (int i = 0; i < num_aliens; i++) {
            if (a.distance < aliens[i].distance) {
                aliens[i] = a;
            }
        }
        if (num_aliens < MAX_ALIENS) {
            aliens[num_aliens++] = a;
        }
        num_years++;
    }

    printf("Number of aliens: %d\n", num_aliens);
    for (int i = 0; i < num_aliens; i++) {
        print_alien(aliens[i]);
    }

    return 0;
}