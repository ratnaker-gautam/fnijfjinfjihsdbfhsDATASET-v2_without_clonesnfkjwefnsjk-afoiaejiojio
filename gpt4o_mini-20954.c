//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: dynamic
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

// Define game constants
#define WIDTH 20
#define HEIGHT 10
#define PACMAN 'P'
#define GHOST 'G'
#define FOOD '.'
#define WALL '#'
#define EMPTY ' '

// Structure to hold the position of characters
typedef struct {
    int x;
    int y;
} Position;

// Function to initialize the game
void initGame(char board[HEIGHT][WIDTH], Position *pacman, Position *ghost) {
    // Initialize board with walls
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                board[i][j] = WALL;
            } else {
                board[i][j] = FOOD; // Fill with food
            }
        }
    }

    // Initialize Pac-Man and Ghost positions
    pacman->x = 1;
    pacman->y = 1;
    ghost->x = 3;
    ghost->y = 3;

    // Place Pac-Man and Ghost on the board
    board[pacman->y][pacman->x] = PACMAN;
    board[ghost->y][ghost->x] = GHOST;
}

// Function to display the board
void displayBoard(char board[HEIGHT][WIDTH]) {
    clear();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            mvaddch(i, j, board[i][j]);
        }
    }
    refresh();
}

// Function to move Pac-Man
void movePacman(char board[HEIGHT][WIDTH], Position *pacman, int dx, int dy) {
    int newX = pacman->x + dx;
    int newY = pacman->y + dy;
    
    if (board[newY][newX] != WALL) {
        // Update positions
        board[pacman->y][pacman->x] = EMPTY; // Clear current position
        pacman->x = newX;
        pacman->y = newY;
        board[pacman->y][pacman->x] = PACMAN; // Set new position
    }
}

// Function to move the Ghost randomly
void moveGhost(char board[HEIGHT][WIDTH], Position *ghost) {
    int moveDirection = rand() % 4; // 0=UP, 1=DOWN, 2=LEFT, 3=RIGHT
    int dx = 0, dy = 0;

    switch (moveDirection) {
        case 0: dy = -1; break; // UP
        case 1: dy = 1; break; // DOWN
        case 2: dx = -1; break; // LEFT
        case 3: dx = 1; break; // RIGHT
    }

    int newX = ghost->x + dx;
    int newY = ghost->y + dy;

    if (board[newY][newX] != WALL) {
        // Update positions
        board[ghost->y][ghost->x] = EMPTY; // Clear current position
        ghost->x = newX;
        ghost->y = newY;
        board[ghost->y][ghost->x] = GHOST; // Set new position
    }
}

// Main Function
int main() {
    // Seed random number generator
    srand(time(NULL));

    // Initialize ncurses
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(FALSE);

    // Create game board and positions
    char board[HEIGHT][WIDTH];
    Position pacman, ghost;
    initGame(board, &pacman, &ghost);
    
    int ch;
    while (1) {
        displayBoard(board);
        ch = getch();

        switch (ch) {
            case 'w': movePacman(board, &pacman, 0, -1); break; // Up
            case 's': movePacman(board, &pacman, 0, 1); break; // Down
            case 'a': movePacman(board, &pacman, -1, 0); break; // Left
            case 'd': movePacman(board, &pacman, 1, 0); break; // Right
            case 'q': goto end; // Quit
        }
        
        // Move ghost
        moveGhost(board, &ghost);
    }

end:
    endwin(); // Close ncurses
    return 0;
}