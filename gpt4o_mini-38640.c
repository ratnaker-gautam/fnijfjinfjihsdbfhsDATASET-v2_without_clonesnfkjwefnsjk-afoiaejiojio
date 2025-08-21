//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define DOT 'o'
#define EMPTY ' '
#define WALL '#'
#define PACMAN 'P'
#define GHOST 'G'

// Function prototypes
void draw(char board[HEIGHT][WIDTH]);
void setup_board(char board[HEIGHT][WIDTH]);
int kbhit(void);
char getch(void);

int main() {
    char board[HEIGHT][WIDTH];
    int pacman_x = 1, pacman_y = 1;
    int ghost_x = 5, ghost_y = 5;
    int ch, score = 0;

    setup_board(board);
    
    // Game loop
    while (1) {
        system("clear"); // Clear the terminal
        draw(board);
        printf("Score: %d\n", score);
        printf("Use arrow keys to move. Press 'q' to quit.\n");

        // Detect keyboard input
        if (kbhit()) {
            ch = getch();
            if (ch == 'q') break; // Quit the game
            else if (ch == 65 && board[pacman_y - 1][pacman_x] != WALL) pacman_y--; // Up
            else if (ch == 66 && board[pacman_y + 1][pacman_x] != WALL) pacman_y++; // Down
            else if (ch == 67 && board[pacman_y][pacman_x + 1] != WALL) pacman_x++; // Right
            else if (ch == 68 && board[pacman_y][pacman_x - 1] != WALL) pacman_x--; // Left
        }

        // Check for collisions
        if (board[pacman_y][pacman_x] == DOT) {
            score++;
            board[pacman_y][pacman_x] = EMPTY; // Eat the dot
        }

        // Move Ghost (naively for simplicity)
        if (ghost_x < pacman_x) ghost_x++;
        else if (ghost_x > pacman_x) ghost_x--;
        if (ghost_y < pacman_y) ghost_y++;
        else if (ghost_y > pacman_y) ghost_y--;
        
        if (pacman_x == ghost_x && pacman_y == ghost_y) {
            printf("Caught by the ghost! Game Over!\n");
            break;
        }

        // Update board with new positions
        setup_board(board);
        board[pacman_y][pacman_x] = PACMAN;
        board[ghost_y][ghost_x] = GHOST;

        usleep(200000); // Slow down the game loop
    }

    return 0;
}

// Function to draw the board
void draw(char board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

// Function to setup the board
void setup_board(char board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                board[i][j] = WALL; // Draw walls
            } else {
                board[i][j] = DOT; // Populate with dots
            }
        }
    }
    // Creating areas with no dots
    board[2][3] = EMPTY;
    board[5][5] = EMPTY;
}

// Function to detect keyboard hit
int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

// Function to get a character with no blocking
char getch(void) {
    return getchar();
}