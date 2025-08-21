//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: authentic
#include <ncurses.h>
#include <stdlib.h>
#include <unistd.h>

#define WALL 'X'
#define EMPTY ' '
#define PACMAN 'P'
#define GHOST 'G'
#define DOT '.'

#define WIDTH 20
#define HEIGHT 10

typedef struct {
    int x;
    int y;
} Position;

char maze[HEIGHT][WIDTH + 1] = {
    "XXXXXXXXXXXXXXXXXXXX",
    "X    ..     ..    X",
    "X XXXXXX XXXX XX X",
    "X .    .      .  X",
    "X XXXX XXXXXX XXXX",
    "X        ..    .  X",
    "XXXXXXXXXXXXXXXXXXXX",
    "XXXXXXXXX   XXXXXXXX",
    "X  ..        .  X",
    "XXXXXXXXXXXXXXXXXXXX"
};

Position pacman;
Position ghost;

void initialize() {
    pacman.x = 1;
    pacman.y = 1;
    ghost.x = 8;
    ghost.y = 5;
}

void draw() {
    clear();
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (pacman.x == x && pacman.y == y) {
                mvaddch(y, x, PACMAN);
            } else if (ghost.x == x && ghost.y == y) {
                mvaddch(y, x, GHOST);
            } else {
                mvaddch(y, x, maze[y][x]);
            }
        }
    }
    refresh();
}

void move_pacman(int dy, int dx) {
    int new_x = pacman.x + dx;
    int new_y = pacman.y + dy;
    
    if (new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT) {
        if (maze[new_y][new_x] != WALL) {
            pacman.x = new_x;
            pacman.y = new_y;
            // Handle eating dots
            if (maze[new_y][new_x] == DOT) {
                maze[new_y][new_x] = EMPTY; // Remove the dot
            }
        }
    }
}

void move_ghost() {
    if (pacman.x < ghost.x) ghost.x--;
    else if (pacman.x > ghost.x) ghost.x++;
    
    if (pacman.y < ghost.y) ghost.y--;
    else if (pacman.y > ghost.y) ghost.y++;
}

int main() {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(FALSE);
    initialize();
    
    while (1) {
        draw();
        move_ghost();  // Move ghost towards pacman
        int ch = getch();

        switch (ch) {
            case KEY_UP: 
                move_pacman(-1, 0); 
                break;
            case KEY_DOWN: 
                move_pacman(1, 0); 
                break;
            case KEY_LEFT: 
                move_pacman(0, -1); 
                break;
            case KEY_RIGHT: 
                move_pacman(0, 1); 
                break;
            case 'q': 
                endwin(); 
                return 0;
        }
    
        // Check for collision
        if (pacman.x == ghost.x && pacman.y == ghost.y) {
            mvprintw(HEIGHT / 2, WIDTH / 2 - 5, "Game Over!");
            refresh();
            sleep(2);
            break;
        }

        usleep(100000); // Control the speed of the game
    }

    endwin();
    return 0;
}