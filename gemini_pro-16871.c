//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point pos;
    int speed;
    int direction;
} Ghost;

typedef struct {
    Point pos;
    int radius;
} Room;

Ghost ghosts[10];
Room rooms[10];

void init_ghosts() {
    for (int i = 0; i < 10; i++) {
        ghosts[i].pos.x = rand() % 100;
        ghosts[i].pos.y = rand() % 100;
        ghosts[i].speed = rand() % 5 + 1;
        ghosts[i].direction = rand() % 4;
    }
}

void init_rooms() {
    for (int i = 0; i < 10; i++) {
        rooms[i].pos.x = rand() % 100;
        rooms[i].pos.y = rand() % 100;
        rooms[i].radius = rand() % 10 + 1;
    }
}

void move_ghosts() {
    for (int i = 0; i < 10; i++) {
        switch (ghosts[i].direction) {
            case 0: // up
                ghosts[i].pos.y -= ghosts[i].speed;
                break;
            case 1: // down
                ghosts[i].pos.y += ghosts[i].speed;
                break;
            case 2: // left
                ghosts[i].pos.x -= ghosts[i].speed;
                break;
            case 3: // right
                ghosts[i].pos.x += ghosts[i].speed;
                break;
        }

        if (ghosts[i].pos.x < 0) {
            ghosts[i].direction = 3;
        } else if (ghosts[i].pos.x > 100) {
            ghosts[i].direction = 2;
        }

        if (ghosts[i].pos.y < 0) {
            ghosts[i].direction = 1;
        } else if (ghosts[i].pos.y > 100) {
            ghosts[i].direction = 0;
        }
    }
}

void check_collisions() {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (ghosts[i].pos.x == rooms[j].pos.x && ghosts[i].pos.y == rooms[j].pos.y) {
                printf("Ghost %d collided with room %d!\n", i, j);
            }
        }
    }
}

int main() {
    srand(time(NULL));

    init_ghosts();
    init_rooms();

    while (1) {
        move_ghosts();
        check_collisions();
    }

    return 0;
}