//Falcon2-11B DATASET v1.0 Category: Pac-Man Game Clone ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int board[20][20];
    int pacman_x, pacman_y, ghost_x, ghost_y;
    int food_x, food_y;

    // Initialize board
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            board[i][j] = 0;
        }
    }

    // Place food
    food_x = rand() % 20;
    food_y = rand() % 20;
    board[food_x][food_y] = 1;

    // Place ghosts
    ghost_x = rand() % 20;
    ghost_y = rand() % 20;
    board[ghost_x][ghost_y] = 2;

    // Place Pac-Man
    pacman_x = rand() % 20;
    pacman_y = rand() % 20;
    board[pacman_x][pacman_y] = 3;

    // Game loop
    while (1) {
        // Print board
        printf("    A B C D E F G H I J K L M N O P Q R S T U\n");
        for (int i = 0; i < 20; i++) {
            for (int j = 0; j < 20; j++) {
                if (board[i][j] == 0) {
                    printf(". ");
                } else if (board[i][j] == 1) {
                    printf(" * ");
                } else if (board[i][j] == 2) {
                    printf(" # ");
                } else if (board[i][j] == 3) {
                    printf(" P ");
                }
            }
            printf(" | ");
            for (int j = 0; j < 20; j++) {
                printf("   ");
            }
            printf("\n");
        }
        printf("    A B C D E F G H I J K L M N O P Q R S T U\n");
        printf("You: %d,%d\n", pacman_x, pacman_y);
        printf("Ghost: %d,%d\n", ghost_x, ghost_y);
        printf("Food: %d,%d\n", food_x, food_y);

        // Handle user input
        char c;
        while ((c = getchar())!= '\n') {
            // Handle movement
            if (c == 'w') {
                if (pacman_y > 0) {
                    pacman_y--;
                }
            } else if (c == 'a') {
                if (pacman_x > 0) {
                    pacman_x--;
                }
            } else if (c =='s') {
                if (pacman_y < 19) {
                    pacman_y++;
                }
            } else if (c == 'd') {
                if (pacman_x < 19) {
                    pacman_x++;
                }
            } else if (c == 'q') {
                break;
            }

            // Check for collision with food
            if (board[pacman_x][pacman_y] == 1) {
                board[pacman_x][pacman_y] = 0;
                board[food_x][food_y] = 0;
                food_x = rand() % 20;
                food_y = rand() % 20;
                board[food_x][food_y] = 1;
                printf("You ate a piece of fruit!\n");
            }

            // Check for collision with ghost
            if (board[pacman_x][pacman_y] == 2) {
                printf("You were eaten by a ghost!\n");
                break;
            }

            // Check for movement outside board
            if (pacman_x < 0 || pacman_x > 19 || pacman_y < 0 || pacman_y > 19) {
                printf("You moved out of the board!\n");
                break;
            }
        }

        // Handle ghost movement
        if (rand() % 100 < 50) {
            if (ghost_x < 19 && ghost_y < 19) {
                ghost_y++;
            } else if (ghost_x < 19 && ghost_y > 0) {
                ghost_y--;
            } else if (ghost_x > 0 && ghost_y < 19) {
                ghost_x--;
            } else if (ghost_x > 0 && ghost_y > 0) {
                ghost_x--;
                ghost_y++;
            } else if (ghost_x > 0 && ghost_y > 19) {
                ghost_x--;
                ghost_y--;
            } else if (ghost_x < 19 && ghost_y > 19) {
                ghost_x++;
                ghost_y--;
            } else if (ghost_x < 19 && ghost_y < 0) {
                ghost_x++;
                ghost_y++;
            }
        }

        // Check for collision with Pac-Man
        if (pacman_x == ghost_x && pacman_y == ghost_y) {
            printf("You were eaten by a ghost!\n");
            break;
        }

        // Check for collision with walls
        if (pacman_x < 0 || pacman_x > 19 || pacman_y < 0 || pacman_y > 19) {
            printf("You moved out of the board!\n");
            break;
        }

        // Check for collision with food
        if (pacman_x == food_x && pacman_y == food_y) {
            board[pacman_x][pacman_y] = 0;
            board[food_x][food_y] = 0;
            food_x = rand() % 20;
            food_y = rand() % 20;
            board[food_x][food_y] = 1;
            printf("You ate a piece of fruit!\n");
        }
    }

    return 0;
}