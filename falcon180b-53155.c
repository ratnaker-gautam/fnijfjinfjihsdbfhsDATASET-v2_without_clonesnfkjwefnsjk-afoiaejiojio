//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 20
#define NUM_ROBOTS 5

struct Robot {
    int x, y;
    int direction;
};

void initialize(struct Robot* robots) {
    srand(time(NULL));
    for (int i = 0; i < NUM_ROBOTS; i++) {
        robots[i].x = rand() % WIDTH;
        robots[i].y = rand() % HEIGHT;
        robots[i].direction = rand() % 4;
    }
}

void draw(struct Robot* robots) {
    for (int i = 0; i < NUM_ROBOTS; i++) {
        printf("@");
        switch (robots[i].direction) {
            case 0:
                printf("\\");
                break;
            case 1:
                printf("/");
                break;
            case 2:
                printf("|");
                break;
            case 3:
                printf("_");
                break;
        }
    }
}

void move(struct Robot* robots) {
    for (int i = 0; i < NUM_ROBOTS; i++) {
        switch (robots[i].direction) {
            case 0:
                robots[i].y++;
                break;
            case 1:
                robots[i].y--;
                break;
            case 2:
                robots[i].x++;
                break;
            case 3:
                robots[i].x--;
                break;
        }
        if (robots[i].x < 0 || robots[i].x >= WIDTH || robots[i].y < 0 || robots[i].y >= HEIGHT) {
            printf("Robot %d hit the wall.\n", i + 1);
            exit(0);
        }
    }
}

int main() {
    struct Robot robots[NUM_ROBOTS];
    initialize(robots);

    while (1) {
        system("clear");
        draw(robots);
        move(robots);
        usleep(100000);
    }

    return 0;
}