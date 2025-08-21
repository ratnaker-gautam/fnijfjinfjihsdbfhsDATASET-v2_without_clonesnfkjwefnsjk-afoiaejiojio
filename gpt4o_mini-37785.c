//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define GHOST_X 15
#define GHOST_Y 5

char grid[HEIGHT][WIDTH];
int player1_x, player1_y, player2_x, player2_y;
int player1_score = 0, player2_score = 0;

// Function to set the terminal to raw mode
struct termios orig_termios;
void enableRawMode() {
    tcgetattr(STDIN_FILENO, &orig_termios);
    struct termios new_termios = orig_termios;
    new_termios.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &new_termios);
}

// Function to restore terminal settings upon exit
void disableRawMode() {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
}

// Function to check if input key is pressed
int kbhit() {
    struct termios oldt, newt;
    int ch;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    if ((ch = getchar()) != EOF) {
        ungetc(ch, stdin);
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &oldt);
        fcntl(STDIN_FILENO, F_SETFL, oldf);
        return 1;
    }

    tcsetattr(STDIN_FILENO, TCSAFLUSH, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    return 0;
}

// Initialize the game grid
void initializeGrid() {
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            grid[i][j] = '.';

    grid[GHOST_Y][GHOST_X] = 'G'; // Place the ghost
}

// Print the game grid
void printGrid() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == player1_y && j == player1_x) {
                printf("P1 ");
            } else if (i == player2_y && j == player2_x) {
                printf("P2 ");
            } else {
                printf("%c  ", grid[i][j]);
            }
        }
        printf("\n");
    }
    printf("\nScores: P1 = %d, P2 = %d\n", player1_score, player2_score);
}

// Move a player
void movePlayer(int *x, int *y, char direction) {
    grid[*y][*x] = '.'; // Clear the old position

    switch (direction) {
        case 'w': if(*y > 0) (*y)--; break; // up
        case 's': if(*y < HEIGHT - 1) (*y)++; break; // down
        case 'a': if(*x > 0) (*x)--; break; // left
        case 'd': if(*x < WIDTH - 1) (*x)++; break; // right
    }

    // Check for pellet collection
    if (grid[*y][*x] == '.') {
        player1_score++;
    }

    grid[*y][*x] = 'P'; // Mark the new position
}

int main() {
    enableRawMode();
    player1_x = 1; player1_y = 1;
    player2_x = WIDTH - 2; player2_y = HEIGHT - 2;
    initializeGrid();
    
    while (1) {
        printGrid();
        
        if (kbhit()) {
            char input = getchar();
            // Move players based on input
            if (input == 'w') movePlayer(&player1_x, &player1_y, 'w');
            if (input == 's') movePlayer(&player1_x, &player1_y, 's');
            if (input == 'a') movePlayer(&player1_x, &player1_y, 'a');
            if (input == 'd') movePlayer(&player1_x, &player1_y, 'd');

            if (input == 'i') movePlayer(&player2_x, &player2_y, 'w'); // Player 2 up
            if (input == 'k') movePlayer(&player2_x, &player2_y, 's'); // Player 2 down
            if (input == 'j') movePlayer(&player2_x, &player2_y, 'a'); // Player 2 left
            if (input == 'l') movePlayer(&player2_x, &player2_y, 'd'); // Player 2 right

            if (input == 'q') break; // Quit the game
        }
        usleep(100000); // Sleep for a while
    }

    disableRawMode();
    return 0;
}