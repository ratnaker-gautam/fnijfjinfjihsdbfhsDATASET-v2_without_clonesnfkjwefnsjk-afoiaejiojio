//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ALIENS 1000
#define MAX_TIME 1000

struct alien {
    int x;
    int y;
    int z;
    int speed;
};

void init_aliens(struct alien aliens[MAX_ALIENS]) {
    int i;
    for (i = 0; i < MAX_ALIENS; i++) {
        aliens[i].x = rand() % 100;
        aliens[i].y = rand() % 100;
        aliens[i].z = rand() % 100;
        aliens[i].speed = rand() % 10 + 1;
    }
}

int check_invasion(struct alien aliens[MAX_ALIENS]) {
    int i;
    for (i = 0; i < MAX_ALIENS; i++) {
        if (aliens[i].x == 0 && aliens[i].y == 0 && aliens[i].z == 0) {
            return 1;
        }
    }
    return 0;
}

void move_aliens(struct alien aliens[MAX_ALIENS]) {
    int i;
    for (i = 0; i < MAX_ALIENS; i++) {
        aliens[i].x += aliens[i].speed;
        if (aliens[i].x > 100) {
            aliens[i].x = 0;
        }
        aliens[i].y += aliens[i].speed;
        if (aliens[i].y > 100) {
            aliens[i].y = 0;
        }
        aliens[i].z += aliens[i].speed;
        if (aliens[i].z > 100) {
            aliens[i].z = 0;
        }
    }
}

int main() {
    srand(time(NULL));
    struct alien aliens[MAX_ALIENS];
    init_aliens(aliens);
    int invasion = 0;
    int time = 0;
    while (invasion == 0 && time < MAX_TIME) {
        move_aliens(aliens);
        invasion = check_invasion(aliens);
        time++;
    }
    if (invasion == 1) {
        printf("Alien invasion detected in %d seconds.\n", time);
    } else {
        printf("No alien invasion detected in %d seconds.\n", time);
    }
    return 0;
}