//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define INVADERS_ROWS 5
#define INVADERS_COLS 10

// Function to check for keyboard input
int kbhit() {
    struct termios oldt, newt;
    int oldfildes;
    char ch;
    int res;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldfildes = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldfildes | O_NONBLOCK);

    res = read(STDIN_FILENO, &ch, 1);

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldfildes);

    return res;
}

// Function to render the game screen
void render(char player, int player_pos, char invaders[INVADERS_ROWS][INVADERS_COLS]) {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == HEIGHT - 1 && j == player_pos) {
                printf("%c", player);
            } else if (i < INVADERS_ROWS && j < INVADERS_COLS && invaders[i][j] == 'X') {
                printf("%c", invaders[i][j]);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Function to update the invaders positions
void move_invaders(char invaders[INVADERS_ROWS][INVADERS_COLS], int *direction) {
    for (int j = 0; j < INVADERS_COLS; j++) {
        if (invaders[INVADERS_ROWS - 1][j] == 'X') {
            if (*direction > 0 && j == INVADERS_COLS - 1) {
                *direction = -1;
                for (int i = 0; i < INVADERS_ROWS; i++) {
                    for (int k = 0; k < INVADERS_COLS; k++) {
                        if (invaders[i][k] == 'X' && i < INVADERS_ROWS - 1) {
                            invaders[i + 1][k] = 'X';
                            invaders[i][k] = ' ';
                        }
                    }
                }
            } else if (*direction < 0 && j == 0) {
                *direction = 1;
                for (int i = 0; i < INVADERS_ROWS; i++) {
                    for (int k = 0; k < INVADERS_COLS; k++) {
                        if (invaders[i][k] == 'X' && i < INVADERS_ROWS - 1) {
                            invaders[i + 1][k] = 'X';
                            invaders[i][k] = ' ';
                        }
                    }
                }
            }
        }
    }

    for (int j = 0; j < INVADERS_COLS; j++) {
        for (int i = INVADERS_ROWS - 1; i >= 0; i--) {
            if (invaders[i][j] == 'X') {
                invaders[i][j] = ' ';
                invaders[i][j + *direction] = 'X';
            }
        }
    }
}

// Main game function
int main() {
    char player = 'A';
    int player_pos = WIDTH / 2;
    int direction = 1; // Invader movement direction
    char invaders[INVADERS_ROWS][INVADERS_COLS];

    // Initialize the invaders
    for (int i = 0; i < INVADERS_ROWS; i++)
        for (int j = 0; j < INVADERS_COLS; j++)
            invaders[i][j] = 'X';

    while (1) {
        render(player, player_pos, invaders);
        usleep(100000); // Delay for smoother rendering

        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a' && player_pos > 0) {
                player_pos--;
            } else if (ch == 'd' && player_pos < WIDTH - 1) {
                player_pos++;
            } else if (ch == 'q') {
                break; // Quit the game
            }
        }

        // Move invaders
        move_invaders(invaders, &direction);
    }

    return 0;
}