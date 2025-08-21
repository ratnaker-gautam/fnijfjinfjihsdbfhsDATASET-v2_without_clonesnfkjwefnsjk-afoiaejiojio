//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define GHOST_COUNT 3

// Struct to represent a point on the board
typedef struct {
    int x, y;
} Point;

Point pacman, ghosts[GHOST_COUNT];
int score = 0;
char board[HEIGHT][WIDTH];

// Initialize the board
void initialize_board() {
    for(int i = 0; i < HEIGHT; i++)
        for(int j = 0; j < WIDTH; j++) {
            if(i == 0 || i == HEIGHT-1 || j == 0 || j == WIDTH-1)
                board[i][j] = '#'; // Border
            else
                board[i][j] = '.'; // Dots
        }
    board[pacman.y][pacman.x] = 'P'; // Place Pac-Man
    for(int i = 0; i < GHOST_COUNT; i++) {
        ghosts[i].x = rand() % (WIDTH - 2) + 1;
        ghosts[i].y = rand() % (HEIGHT - 2) + 1;
        board[ghosts[i].y][ghosts[i].x] = 'G'; // Place ghost
    }
}

// Draw the board
void draw_board() {
    clear();
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            mvaddch(i, j, board[i][j]);
        }
    }
    mvprintw(HEIGHT, 0, "Score: %d", score);
}

// Move Pac-Man and update floating point score
void update_pacman(int dy, int dx) {
    int new_y = pacman.y + dy;
    int new_x = pacman.x + dx;

    if (board[new_y][new_x] == '.') {
        score++;
    }
    board[pacman.y][pacman.x] = ' '; // Clear old position
    pacman.y = new_y;
    pacman.x = new_x;
    board[new_y][new_x] = 'P'; // New position of Pac-Man
}

// Move ghosts randomly
void move_ghosts() {
    for (int i = 0; i < GHOST_COUNT; i++) {
        int move_y = (rand() % 3) - 1; // -1, 0, or 1
        int move_x = (rand() % 3) - 1; // -1, 0, or 1
        int new_ghost_y = ghosts[i].y + move_y;
        int new_ghost_x = ghosts[i].x + move_x;

        if (new_ghost_y > 0 && new_ghost_y < HEIGHT-1 && new_ghost_x > 0 && new_ghost_x < WIDTH-1) {
            board[ghosts[i].y][ghosts[i].x] = ' '; // Clear old ghost position
            ghosts[i].y = new_ghost_y;
            ghosts[i].x = new_ghost_x;
            board[new_ghost_y][new_ghost_x] = 'G'; // New ghost position
        }
    }
}

// Main game loop
int main() {
    srand(time(NULL));
    initscr(); // Start curses mode
    noecho(); // Don't echo pressed keys
    cbreak(); // Disable line buffering
    keypad(stdscr, TRUE); // Enable function keys and arrow keys

    // Initialize Pac-Man position
    pacman.x = WIDTH / 2;
    pacman.y = HEIGHT / 2;

    initialize_board();

    while (1) {
        draw_board();
        move_ghosts();

        int input = getch(); // Get user input
        switch (input) {
            case KEY_UP:    update_pacman(-1, 0); break;
            case KEY_DOWN:  update_pacman(1, 0); break;
            case KEY_LEFT:  update_pacman(0, -1); break;
            case KEY_RIGHT: update_pacman(0, 1); break;
            case 'q': // Quit the game when 'q' is pressed
                endwin();
                exit(0);
        }

        // Check for collisions with ghosts
        for (int i = 0; i < GHOST_COUNT; i++) {
            if (pacman.x == ghosts[i].x && pacman.y == ghosts[i].y) {
                clear();
                mvprintw(HEIGHT / 2, WIDTH / 2 - 6, "Game Over!");
                mvprintw(HEIGHT / 2 + 1, WIDTH / 2 - 6, "Final Score: %d", score);
                refresh();
                sleep(2);
                endwin();
                exit(0);
            }
        }

        usleep(100000); // Sleep to slow down game
    }
    endwin(); // End curses mode
    return 0;
}