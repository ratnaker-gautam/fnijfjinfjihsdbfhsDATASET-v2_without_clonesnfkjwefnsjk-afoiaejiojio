//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: expert-level
#include <ncurses.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10

typedef struct {
    int x;
    int y;
} Position;

void initialize();
void drawWalls();
void drawPacman(Position pacman);
void drawGhost(Position ghost);
void eraseEntity(Position pos);
void gameLoop();

int main() {
    initialize();
    gameLoop();
    endwin(); // End ncurses mode
    return 0;
}

void initialize() {
    initscr();               // Initialize the window
    cbreak();                // Line buffering disabled, pass on everything
    noecho();                // Don't echo() while we do getch
    keypad(stdscr, TRUE);    // Enable special keys capture
    nodelay(stdscr, TRUE);   // Don't block on getch
    curs_set(0);             // Hide the cursor
}

void drawWalls() {
    for (int i = 0; i < WIDTH; i++) {
        mvaddch(0, i, '#');
        mvaddch(HEIGHT - 1, i, '#');
    }
    for (int i = 0; i < HEIGHT; i++) {
        mvaddch(i, 0, '#');
        mvaddch(i, WIDTH - 1, '#');
    }
}

void drawPacman(Position pacman) {
    mvaddch(pacman.y, pacman.x, 'C'); // Draw Pac-Man as 'C'
}

void drawGhost(Position ghost) {
    mvaddch(ghost.y, ghost.x, 'G'); // Draw Ghost as 'G'
}

void eraseEntity(Position pos) {
    mvaddch(pos.y, pos.x, ' '); // Erase entity by drawing a blank
}

void gameLoop() {
    Position pacman = {1, 1};
    Position ghost = {5, 5};
    int ch;

    while(1) {
        // Draw walls and entities
        clear();
        drawWalls();
        drawPacman(pacman);
        drawGhost(ghost);
        refresh(); // Render the screen

        // Non-blocking input
        ch = getch();
        switch(ch) {
            case KEY_UP:
                if (pacman.y > 1) pacman.y--;
                break;
            case KEY_DOWN:
                if (pacman.y < HEIGHT - 2) pacman.y++;
                break;
            case KEY_LEFT:
                if (pacman.x > 1) pacman.x--;
                break;
            case KEY_RIGHT:
                if (pacman.x < WIDTH - 2) pacman.x++;
                break;
            case 'q': // Quit the game
                return;
        }

        // Ghost AI (simple random movement)
        int ghostMovement = rand() % 4;
        eraseEntity(ghost);
        switch(ghostMovement) {
            case 0: // Move up
                if (ghost.y > 1) ghost.y--;
                break;
            case 1: // Move down
                if (ghost.y < HEIGHT - 2) ghost.y++;
                break;
            case 2: // Move left
                if (ghost.x > 1) ghost.x--;
                break;
            case 3: // Move right
                if (ghost.x < WIDTH - 2) ghost.x++;
                break;
        }
        
        // Check for collision
        if (pacman.x == ghost.x && pacman.y == ghost.y) {
            mvprintw(HEIGHT, 0, "You were caught by the ghost! Game Over.");
            refresh();
            sleep(2);
            return; // End game
        }

        usleep(100000); // Small delay to control frame rate
    }
}