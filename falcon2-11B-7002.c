//Falcon2-11B DATASET v1.0 Category: Pac-Man Game Clone ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Initialize game variables
    int pacman_x = 100;
    int pacman_y = 100;
    int ghost_x[4] = {200, 300, 400, 500};
    int ghost_y[4] = {100, 200, 300, 400};
    int score = 0;
    int lives = 3;
    int eat_pacman_time = 1000;
    int eat_ghost_time = 10000;
    int game_over = 0;

    // Game loop
    while (game_over == 0) {
        // Move Pacman
        pacman_x = pacman_x + (rand() % 10) - 5;
        pacman_y = pacman_y + (rand() % 10) - 5;

        // Move ghosts
        for (int i = 0; i < 4; i++) {
            ghost_x[i] = ghost_x[i] + (rand() % 10) - 5;
            ghost_y[i] = ghost_y[i] + (rand() % 10) - 5;
        }

        // Draw game
        printf("Score: %d\nLives: %d\n", score, lives);
        printf("Pacman: (%d, %d)\n", pacman_x, pacman_y);
        for (int i = 0; i < 4; i++) {
            printf("Ghost %d: (%d, %d)\n", i + 1, ghost_x[i], ghost_y[i]);
        }

        // Check collisions
        for (int i = 0; i < 4; i++) {
            if ((pacman_x == ghost_x[i]) && (pacman_y == ghost_y[i])) {
                lives--;
                printf("Game Over!\n");
                game_over = 1;
                break;
            }
        }

        // Check if Pacman eats ghost
        for (int i = 0; i < 4; i++) {
            if ((pacman_x == ghost_x[i]) && (pacman_y == ghost_y[i])) {
                score++;
                printf("Pacman eats ghost %d!\n", i + 1);
                eat_ghost_time = (rand() % 1000) + 500;
            }
        }

        // Check if Pacman eats pacman
        if ((pacman_x == pacman_x) && (pacman_y == pacman_y)) {
            game_over = 1;
            break;
        }

        // Wait
        sleep(eat_pacman_time);
        sleep(eat_ghost_time);
    }

    // End game
    printf("Game over!\n");

    return 0;
}