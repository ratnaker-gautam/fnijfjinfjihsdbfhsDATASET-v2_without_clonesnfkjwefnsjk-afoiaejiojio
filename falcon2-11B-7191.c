//Falcon2-11B DATASET v1.0 Category: Pac-Man Game Clone ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 400
#define HEIGHT 300
#define P_X 0
#define P_Y 0
#define P_DIRECTION 0
#define P_SPEED 4

#define P_CHASE_SPEED 2
#define P_MOVE_SPEED 2

typedef struct {
    int x, y;
    int direction;
} Point;

Point pacman;

int main() {
    srand(time(0)); // seed random number generator

    // initialize pacman position
    pacman.x = (WIDTH / 2) - 10;
    pacman.y = (HEIGHT / 2) - 10;
    pacman.direction = 0;

    // game loop
    while (1) {
        int move = 0;

        // process user input
        switch (getchar()) {
            case 'w':
                if (pacman.direction == 0) {
                    pacman.direction = 2;
                } else if (pacman.direction == 2) {
                    pacman.direction = 0;
                } else if (pacman.direction == 3) {
                    pacman.direction = 1;
                }
                break;
            case's':
                if (pacman.direction == 0) {
                    pacman.direction = 3;
                } else if (pacman.direction == 3) {
                    pacman.direction = 0;
                } else if (pacman.direction == 1) {
                    pacman.direction = 2;
                }
                break;
            case 'a':
                if (pacman.direction == 2) {
                    pacman.direction = 0;
                } else if (pacman.direction == 0) {
                    pacman.direction = 1;
                } else if (pacman.direction == 1) {
                    pacman.direction = 3;
                }
                break;
            case 'd':
                if (pacman.direction == 1) {
                    pacman.direction = 2;
                } else if (pacman.direction == 2) {
                    pacman.direction = 1;
                } else if (pacman.direction == 3) {
                    pacman.direction = 0;
                }
                break;
            default:
                break;
        }

        // move pacman
        if (pacman.direction == 0) {
            pacman.x += P_MOVE_SPEED;
        } else if (pacman.direction == 1) {
            pacman.x -= P_MOVE_SPEED;
        } else if (pacman.direction == 2) {
            pacman.y += P_MOVE_SPEED;
        } else if (pacman.direction == 3) {
            pacman.y -= P_MOVE_SPEED;
        }

        // move ghosts
        for (int i = 0; i < 4; i++) {
            int x = (WIDTH / 2) - 10 + 20 * (i % 2);
            int y = (HEIGHT / 2) - 10 + 20 * (i / 2);
            int dx = 0, dy = 0;

            switch (i) {
                case 0:
                    dx = -P_CHASE_SPEED;
                    break;
                case 1:
                    dx = P_CHASE_SPEED;
                    break;
                case 2:
                    dy = -P_CHASE_SPEED;
                    break;
                case 3:
                    dy = P_CHASE_SPEED;
                    break;
            }

            int newx = x + dx;
            int newy = y + dy;

            if (newx >= 0 && newx < WIDTH && newy >= 0 && newy < HEIGHT) {
                x = newx;
                y = newy;
            }
        }

        // draw pacman
        printf("P: (%d, %d)\n", pacman.x, pacman.y);
        printf("D: %d\n", pacman.direction);

        // check for collisions with ghosts
        for (int i = 0; i < 4; i++) {
            int x = (WIDTH / 2) - 10 + 20 * (i % 2);
            int y = (HEIGHT / 2) - 10 + 20 * (i / 2);
            int dx = 0, dy = 0;

            switch (i) {
                case 0:
                    dx = -P_CHASE_SPEED;
                    break;
                case 1:
                    dx = P_CHASE_SPEED;
                    break;
                case 2:
                    dy = -P_CHASE_SPEED;
                    break;
                case 3:
                    dy = P_CHASE_SPEED;
                    break;
            }

            int newx = x + dx;
            int newy = y + dy;

            if (newx >= 0 && newx < WIDTH && newy >= 0 && newy < HEIGHT && (newx == pacman.x && newy == pacman.y)) {
                printf("GHOST EATEN!\n");
                break;
            }
        }

        // check for pacman eating a dot
        if (pacman.x >= 0 && pacman.x < WIDTH && pacman.y >= 0 && pacman.y < HEIGHT) {
            if (pacman.x == (WIDTH / 2) - 10 && pacman.y == (HEIGHT / 2) - 10) {
                printf("LEVEL COMPLETED!\n");
                break;
            }
        }

        // check for ghost collision with each other
        for (int i = 0; i < 4; i++) {
            for (int j = i + 1; j < 4; j++) {
                int x = (WIDTH / 2) - 10 + 20 * (i % 2);
                int y = (HEIGHT / 2) - 10 + 20 * (i / 2);
                int dx = 0, dy = 0;

                switch (i) {
                    case 0:
                        dx = -P_CHASE_SPEED;
                        break;
                    case 1:
                        dx = P_CHASE_SPEED;
                        break;
                    case 2:
                        dy = -P_CHASE_SPEED;
                        break;
                    case 3:
                        dy = P_CHASE_SPEED;
                        break;
                }

                switch (j) {
                    case 0:
                        dx = -P_CHASE_SPEED;
                        break;
                    case 1:
                        dx = P_CHASE_SPEED;
                        break;
                    case 2:
                        dy = -P_CHASE_SPEED;
                        break;
                    case 3:
                        dy = P_CHASE_SPEED;
                        break;
                }

                int newx = x + dx;
                int newy = y + dy;

                if (newx >= 0 && newx < WIDTH && newy >= 0 && newy < HEIGHT && (newx == x && newy == y)) {
                    printf("GHOST DESTROYED!\n");
                    break;
                }
            }
        }

        sleep(0.05);
    }

    return 0;
}