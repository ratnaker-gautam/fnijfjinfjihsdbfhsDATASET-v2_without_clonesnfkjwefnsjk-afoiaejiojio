//Falcon2-11B DATASET v1.0 Category: Pac-Man Game Clone ; Style: mathematical
#include <stdio.h>
#include <math.h>

const int WIDTH = 20;
const int HEIGHT = 15;

const int PELLET_SIZE = 10;
const int GHOST_SIZE = 20;
const int PLAYER_SIZE = 30;

const int SCREEN_WIDTH = WIDTH * PELLET_SIZE + GHOST_SIZE + PLAYER_SIZE;
const int SCREEN_HEIGHT = HEIGHT * PELLET_SIZE;

const int PELLET_VELOCITY = 1;
const int GHOST_VELOCITY = 2;
const int PLAYER_VELOCITY = 3;

int main() {
    // Initialize game state
    int pellets[HEIGHT][WIDTH];
    int ghosts[2][HEIGHT][WIDTH];
    int player[2][HEIGHT][WIDTH];

    int pellets_left = 0;
    int ghosts_left = 2;
    int player_left = 1;

    // Game loop
    while (pellets_left > 0 && ghosts_left > 0 && player_left > 0) {
        // Clear screen
        for (int y = 0; y < SCREEN_HEIGHT; y++) {
            for (int x = 0; x < SCREEN_WIDTH; x++) {
                printf(" ");
            }
            printf("\n");
        }

        // Update pellets
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                if (pellets[y][x] > 0) {
                    pellets[y][x]--;
                }
            }
        }

        // Update ghosts
        for (int i = 0; i < ghosts_left; i++) {
            for (int y = 0; y < HEIGHT; y++) {
                for (int x = 0; x < WIDTH; x++) {
                    if (ghosts[i][y][x] > 0) {
                        ghosts[i][y][x]--;
                    }
                }
            }
        }

        // Update player
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                if (player[0][y][x] > 0) {
                    player[0][y][x]--;
                }
                if (player[1][y][x] > 0) {
                    player[1][y][x]--;
                }
            }
        }

        // Handle player movement
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                if (player[0][y][x] > 0) {
                    printf("P");
                }
                if (player[1][y][x] > 0) {
                    printf("G");
                }
            }
            printf("\n");
        }

        // Handle ghost movement
        for (int i = 0; i < ghosts_left; i++) {
            for (int y = 0; y < HEIGHT; y++) {
                for (int x = 0; x < WIDTH; x++) {
                    if (ghosts[i][y][x] > 0) {
                        printf("G");
                    }
                }
                printf("\n");
            }
        }

        // Handle pellet movement
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                if (pellets[y][x] > 0) {
                    printf("P");
                }
            }
            printf("\n");
        }

        // Handle collisions
        int collision = 0;
        for (int i = 0; i < ghosts_left; i++) {
            for (int y = 0; y < HEIGHT; y++) {
                for (int x = 0; x < WIDTH; x++) {
                    if (ghosts[i][y][x] > 0 && player[1][y][x] > 0) {
                        collision++;
                        printf("Ghost ate player!\n");
                    }
                }
            }
        }

        if (collision > 0) {
            printf("Game over!\n");
            break;
        }

        // Handle game over condition
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                if (pellets[y][x] > 0 && player_left > 0) {
                    player_left--;
                }
                if (pellets[y][x] <= 0 && ghosts_left > 0) {
                    ghosts_left--;
                }
            }
        }

        // Handle game over condition
        if (pellets_left <= 0 || ghosts_left <= 0 || player_left <= 0) {
            printf("Game over!\n");
            break;
        }

        // Handle player movement
        int x = 0;
        int y = 0;
        for (int i = 0; i < player_left; i++) {
            for (int j = 0; j < HEIGHT; j++) {
                for (int k = 0; k < WIDTH; k++) {
                    if (player[i][j][k] > 0) {
                        if (j > 0 && player[i][j-1][k] == 0) {
                            y--;
                        }
                        if (j < HEIGHT-1 && player[i][j+1][k] == 0) {
                            y++;
                        }
                        if (k > 0 && player[i][j][k-1] == 0) {
                            x--;
                        }
                        if (k < WIDTH-1 && player[i][j][k+1] == 0) {
                            x++;
                        }
                        printf("Player moves: (%d, %d)\n", x, y);
                        player[i][j][k] = 0;
                    }
                }
            }
        }
    }

    return 0;
}