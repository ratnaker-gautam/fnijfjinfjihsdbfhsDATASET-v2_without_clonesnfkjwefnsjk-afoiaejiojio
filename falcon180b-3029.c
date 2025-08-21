//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_TRIES 10000
#define MAX_ALIENS 100

struct alien {
    int x;
    int y;
    int speed;
    int direction;
};

void init_aliens(struct alien aliens[], int num_aliens) {
    int i;
    for (i = 0; i < num_aliens; i++) {
        aliens[i].x = rand() % 80 + 1;
        aliens[i].y = rand() % 24 + 1;
        aliens[i].speed = rand() % 3 + 1;
        aliens[i].direction = rand() % 2? 1 : -1;
    }
}

void move_aliens(struct alien aliens[], int num_aliens) {
    int i;
    for (i = 0; i < num_aliens; i++) {
        aliens[i].x += aliens[i].speed * aliens[i].direction;
        if (aliens[i].x < 1 || aliens[i].x > 80)
            aliens[i].direction = -aliens[i].direction;
        if (aliens[i].y < 1 || aliens[i].y > 24)
            aliens[i].direction = -aliens[i].direction;
    }
}

int check_collision(int x, int y) {
    if (x < 1 || x > 80 || y < 1 || y > 24)
        return 0;
    return 1;
}

int main() {
    srand(time(NULL));
    int num_aliens = rand() % MAX_ALIENS + 1;
    struct alien aliens[MAX_ALIENS];
    init_aliens(aliens, num_aliens);

    int earth_x = 40;
    int earth_y = 12;
    int earth_radius = 4;
    int num_tries = 0;

    while (num_tries < MAX_TRIES) {
        move_aliens(aliens, num_aliens);

        int i;
        for (i = 0; i < num_aliens; i++) {
            if (check_collision(aliens[i].x, aliens[i].y)) {
                printf("Alien invasion successful!\n");
                return 0;
            }
        }

        if (check_collision(earth_x, earth_y)) {
            printf("Earth destroyed!\n");
            return 1;
        }

        num_tries++;
    }

    printf("Earth survived the invasion!\n");
    return 0;
}