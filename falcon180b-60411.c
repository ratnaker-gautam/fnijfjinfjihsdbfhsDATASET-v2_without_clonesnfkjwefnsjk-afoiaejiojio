//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ALIENS 1000
#define MAX_DAYS 365
#define INITIAL_ALIENS 10
#define INITIAL_DAYS 1
#define PROBABILITY_INCREASE 0.1

struct Alien {
    int x;
    int y;
    int speed;
    int days_left;
};

void init_aliens(struct Alien aliens[], int num_aliens) {
    for (int i = 0; i < num_aliens; i++) {
        aliens[i].x = rand() % 100;
        aliens[i].y = rand() % 100;
        aliens[i].speed = rand() % 10 + 1;
        aliens[i].days_left = INITIAL_DAYS;
    }
}

void move_aliens(struct Alien aliens[], int num_aliens) {
    for (int i = 0; i < num_aliens; i++) {
        aliens[i].x += aliens[i].speed;
        if (aliens[i].x >= 100) {
            aliens[i].x = 0;
        }
        aliens[i].y += aliens[i].speed;
        if (aliens[i].y >= 100) {
            aliens[i].y = 0;
        }
    }
}

void print_aliens(struct Alien aliens[], int num_aliens) {
    for (int i = 0; i < num_aliens; i++) {
        printf("Alien %d: (%d, %d)\n", i, aliens[i].x, aliens[i].y);
    }
}

int main() {
    srand(time(NULL));

    struct Alien aliens[MAX_ALIENS];
    int num_aliens = INITIAL_ALIENS;

    init_aliens(aliens, num_aliens);

    int days = INITIAL_DAYS;

    while (days > 0) {
        move_aliens(aliens, num_aliens);

        for (int i = 0; i < num_aliens; i++) {
            if (aliens[i].days_left == 0) {
                printf("Alien %d has been defeated!\n", i);
                num_aliens--;
                aliens[i] = aliens[num_aliens];
            } else {
                aliens[i].days_left--;
            }
        }

        days--;
    }

    return 0;
}