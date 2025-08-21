//MISTRAL-7B DATASET v1.0 Category: Haunted House Simulator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <string.h>
#include <math.h>

#define HAUNTED_HOUSE_WIDTH 20
#define HAUNTED_HOUSE_HEIGHT 10
#define GHOST_RADIUS 1
#define NUM_GHOSTS 5
#define GHOST_SPEED 1

typedef struct {
    int x;
    int y;
} point;

typedef struct {
    point position;
    double speed_x;
    double speed_y;
} ghost;

void haunted_house_setup(point *house) {
    house->x = HAUNTED_HOUSE_WIDTH / 2;
    house->y = HAUNTED_HOUSE_HEIGHT / 2;
}

void haunted_house_print(point house) {
    int i, j;

    for (i = 0; i < HAUNTED_HOUSE_HEIGHT; i++) {
        for (j = 0; j < HAUNTED_HOUSE_WIDTH; j++) {
            if (i < 2 || i > HAUNTED_HOUSE_HEIGHT - 2 || j < 2 || j > HAUNTED_HOUSE_WIDTH - 2) {
                printf("#");
            } else if (i == house.y && j == house.x) {
                printf("O");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void ghost_move(ghost *ghost) {
    double dx, dy;

    dx = cos(ghost->speed_x) * GHOST_SPEED;
    dy = sin(ghost->speed_y) * GHOST_SPEED;

    ghost->position.x += dx;
    ghost->position.y += dy;

    if (ghost->position.x < 0 || ghost->position.x >= HAUNTED_HOUSE_WIDTH ||
        ghost->position.y < 0 || ghost->position.y >= HAUNTED_HOUSE_HEIGHT) {
        ghost->speed_x = -ghost->speed_x;
        ghost->speed_y = -ghost->speed_y;
    }
}

void haunted_house_simulator(void) {
    point house;
    point ghost_positions[NUM_GHOSTS];
    ghost ghosts[NUM_GHOSTS];
    int i;

    haunted_house_setup(&house);

    for (i = 0; i < NUM_GHOSTS; i++) {
        haunted_house_setup(&ghost_positions[i]);
        ghosts[i].position = ghost_positions[i];
        ghosts[i].speed_x = (rand() % 2 == 0) ? 1 : -1;
        ghosts[i].speed_y = (rand() % 2 == 0) ? 1 : -1;
    }

    while (1) {
        system("clear");
        haunted_house_print(house);

        for (i = 0; i < NUM_GHOSTS; i++) {
            ghost_move(&ghosts[i]);
            printf("G");
            printf("%d %d\n", ghosts[i].position.x, ghosts[i].position.y);
        }

        usleep(100000);
    }
}

int main(void) {
    haunted_house_simulator();

    return EXIT_SUCCESS;
}