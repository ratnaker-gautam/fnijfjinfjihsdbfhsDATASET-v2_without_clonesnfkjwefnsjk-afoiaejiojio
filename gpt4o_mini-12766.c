//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: excited
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define PACMAN 'C'
#define GHOST 'G'
#define POINT '.'

typedef struct {
    int x, y;
} Position;

void draw_board(char board[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            mvaddch(y, x, board[y][x]);
        }
    }
}

void init_gameboard(char board[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            board[y][x] = POINT;
        }
    }
    board[1][1] = PACMAN;
    board[HEIGHT - 2][WIDTH - 2] = GHOST;
}

void move_pacman(Position *pacman, char board[HEIGHT][WIDTH], int dx, int dy) {
    int new_x = pacman->x + dx;
    int new_y = pacman->y + dy;

    if (new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT) {
        if (board[new_y][new_x] == POINT) {
            board[pacman->y][pacman->x] = POINT;
            pacman->x = new_x;
            pacman->y = new_y;
            board[pacman->y][pacman->x] = PACMAN;
        }
    }
}

void move_ghost(Position *ghost, char board[HEIGHT][WIDTH]) {
    int directions[4][2] = { {0,1}, {1,0}, {0,-1}, {-1,0} }; // Up, Right, Down, Left
    srand(time(0));
    int dir = rand() % 4;

    int new_x = ghost->x + directions[dir][0];
    int new_y = ghost->y + directions[dir][1];

    if (new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT && 
        board[new_y][new_x] != PACMAN) {
        board[ghost->y][ghost->x] = POINT; // Clear old position
        ghost->x = new_x;
        ghost->y = new_y;
        board[ghost->y][ghost->x] = GHOST; // New position for the ghost
    }
}

int main() {
    initscr();            // Start ncurses mode
    curs_set(0);         // Hide cursor
    noecho();            // Don't print input characters
    keypad(stdscr, TRUE); // Enable arrow keys
    timeout(100);        // Non-blocking input after 100 ms

    char board[HEIGHT][WIDTH];
    init_gameboard(board);

    Position pacman = {1, 1};
    Position ghost = {HEIGHT - 2, WIDTH - 2};

    while (1) {
        clear(); // Clear the screen
        draw_board(board);
        refresh();

        int input = getch();
        switch (input) {
            case 'w': move_pacman(&pacman, board, 0, -1); break; // Up
            case 's': move_pacman(&pacman, board, 0, 1); break;  // Down
            case 'a': move_pacman(&pacman, board, -1, 0); break; // Left
            case 'd': move_pacman(&pacman, board, 1, 0); break;  // Right
            case 'q': endwin(); return 0; // Quit game
        }

        move_ghost(&ghost, board);
        
        if (pacman.x == ghost.x && pacman.y == ghost.y) {
            mvprintw(HEIGHT / 2, WIDTH / 2 - 6, "GAME OVER!");
            refresh();
            getch();
            break;
        }
    }

    endwin(); // End ncurses mode
    return 0;
}