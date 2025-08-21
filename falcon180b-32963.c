//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ALIENS 100
#define MAX_TIME 1000

struct alien {
    int x;
    int y;
    int health;
    int speed;
};

void init_aliens(struct alien aliens[MAX_ALIENS]) {
    int i;
    for (i = 0; i < MAX_ALIENS; i++) {
        aliens[i].x = rand() % 50;
        aliens[i].y = rand() % 50;
        aliens[i].health = rand() % 10 + 1;
        aliens[i].speed = rand() % 5 + 1;
    }
}

void print_aliens(struct alien aliens[MAX_ALIENS]) {
    int i;
    for (i = 0; i < MAX_ALIENS; i++) {
        printf("Alien %d: x=%d, y=%d, health=%d, speed=%d\n", i, aliens[i].x, aliens[i].y, aliens[i].health, aliens[i].speed);
    }
}

void move_aliens(struct alien aliens[MAX_ALIENS]) {
    int i;
    for (i = 0; i < MAX_ALIENS; i++) {
        aliens[i].x += aliens[i].speed;
        if (aliens[i].x >= 50) {
            aliens[i].x = 0;
        } else if (aliens[i].x < 0) {
            aliens[i].x = 49;
        }
    }
}

void attack_aliens(struct alien aliens[MAX_ALIENS]) {
    int i;
    for (i = 0; i < MAX_ALIENS; i++) {
        if (aliens[i].health > 0) {
            printf("Alien %d attacks!\n", i);
        }
    }
}

int main() {
    srand(time(NULL));
    struct alien aliens[MAX_ALIENS];
    init_aliens(aliens);

    int time = 0;
    while (time < MAX_TIME) {
        printf("Time: %d\n", time);
        print_aliens(aliens);
        move_aliens(aliens);
        attack_aliens(aliens);
        time++;
    }

    return 0;
}