//Falcon2-11B DATASET v1.0 Category: Pac-Man Game Clone ; Style: mathematical
#include <stdio.h>
#include <stdbool.h>

typedef struct {
    int x;
    int y;
    int score;
} Pacman;

typedef struct {
    int x;
    int y;
    int direction;
} Ghost;

int main() {
    Pacman pacman = {0, 0, 0};
    Ghost ghost = {0, 0, 0};

    printf("Welcome to C Pac-Man Game Clone!\n");
    printf("Press 'q' to quit.\n");

    while (true) {
        printf("Pacman's Position: (%d, %d)\n", pacman.x, pacman.y);
        printf("Pacman's Score: %d\n", pacman.score);

        printf("Ghost's Position: (%d, %d)\n", ghost.x, ghost.y);
        printf("Ghost's Direction: %d\n", ghost.direction);

        if (pacman.x == ghost.x && pacman.y == ghost.y) {
            printf("You got eaten by the ghost!\n");
            break;
        }

        if (ghost.direction == 1) {
            ghost.y += 1;
        } else if (ghost.direction == 2) {
            ghost.y -= 1;
        } else if (ghost.direction == 3) {
            ghost.x += 1;
        } else if (ghost.direction == 4) {
            ghost.x -= 1;
        } else {
            ghost.direction = 1;
        }

        if (ghost.x < 0 || ghost.x > 10 || ghost.y < 0 || ghost.y > 10) {
            ghost.direction = 5;
        }

        if (pacman.x == 0 && pacman.y == 0) {
            pacman.score++;
        }

        if (pacman.score >= 10) {
            printf("You win!\n");
            break;
        }

        printf("Press any key to continue.\n");
        getchar();
    }

    return 0;
}