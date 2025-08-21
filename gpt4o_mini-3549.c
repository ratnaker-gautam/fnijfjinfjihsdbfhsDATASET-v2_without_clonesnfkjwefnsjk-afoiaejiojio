//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_GHOSTS 4

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point position;
} Ghost;

Point pacman;
Ghost ghosts[MAX_GHOSTS];
int score = 0;
int ch;

void initGame() {
    pacman.x = WIDTH / 2;
    pacman.y = HEIGHT / 2;

    for (int i = 0; i < MAX_GHOSTS; i++) {
        ghosts[i].position.x = rand() % WIDTH;
        ghosts[i].position.y = rand() % HEIGHT;
    }

    initscr();
    noecho();
    cbreak();
    curs_set(0);
    nodelay(stdscr, TRUE);
}

void draw() {
    clear();
    for (int x = 0; x < WIDTH + 2; x++) {
        mvaddch(0, x, '#');
        mvaddch(HEIGHT + 1, x, '#');
    }
    
    for (int y = 1; y <= HEIGHT; y++) {
        mvaddch(y, 0, '#');
        mvaddch(y, WIDTH + 1, '#');
    }

    mvaddch(pacman.y + 1, pacman.x + 1, 'P');
    for (int i = 0; i < MAX_GHOSTS; i++) {
        mvaddch(ghosts[i].position.y + 1, ghosts[i].position.x + 1, 'G');
    }

    mvprintw(HEIGHT + 2, 0, "Score: %d", score);
    refresh();
}

void update() {
    if (ch == 'w' && pacman.y > 0) pacman.y--;
    else if (ch == 's' && pacman.y < HEIGHT - 1) pacman.y++;
    else if (ch == 'a' && pacman.x > 0) pacman.x--;
    else if (ch == 'd' && pacman.x < WIDTH - 1) pacman.x++;

    // Check collision with ghosts
    for (int i = 0; i < MAX_GHOSTS; i++) {
        if (ghosts[i].position.x == pacman.x && ghosts[i].position.y == pacman.y) {
            endwin();
            exit(0); // End game on collision
        }
    }

    // Randomly move ghosts
    for (int i = 0; i < MAX_GHOSTS; i++) {
        int dir = rand() % 4;
        if (dir == 0 && ghosts[i].position.y > 0) ghosts[i].position.y--; // up
        else if (dir == 1 && ghosts[i].position.y < HEIGHT - 1) ghosts[i].position.y++; // down
        else if (dir == 2 && ghosts[i].position.x > 0) ghosts[i].position.x--; // left
        else if (dir == 3 && ghosts[i].position.x < WIDTH - 1) ghosts[i].position.x++; // right
    }
    score++;
}

int main() {
    initGame();
    
    while (1) {
        ch = getch();
        update();
        draw();
        usleep(100000); // Sleep to control game speed
    }
    
    endwin();
    return 0;
}