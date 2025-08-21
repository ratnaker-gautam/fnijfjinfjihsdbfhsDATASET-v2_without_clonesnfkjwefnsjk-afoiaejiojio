//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define PACMAN 'C'
#define GHOST 'G'
#define FOOD '.'
#define EMPTY ' '

typedef struct {
    int x, y;
} Position;

void setup();
void draw();
void update();
void input();
void logic();
int collision(Position a, Position b);
void drawGameOver();

char grid[HEIGHT][WIDTH];
Position pacman;
Position ghost;
int score = 0;
int gameOver = 0;

int main() {
    srand(time(NULL));
    setup();
    while (!gameOver) {
        draw();
        input();
        logic();
        usleep(100000);
    }
    drawGameOver();
    endwin();
    return 0;
}

void setup() {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                grid[i][j] = '#'; // border
            } else if (rand() % 5 == 0) {
                grid[i][j] = FOOD; // food
            } else {
                grid[i][j] = EMPTY; // empty space
            }
        }
    }
    pacman.x = 1;
    pacman.y = 1;
    ghost.x = WIDTH - 2;
    ghost.y = HEIGHT - 2;

    grid[pacman.y][pacman.x] = PACMAN;
    grid[ghost.y][ghost.x] = GHOST;
}

void draw() {
    clear();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            mvaddch(i, j, grid[i][j]);
        }
    }
    mvprintw(HEIGHT + 1, 0, "Score: %d", score);
    refresh();
}

void input() {
    timeout(100);
    int ch = getch();
    switch (ch) {
        case KEY_UP: 
            if (grid[pacman.y - 1][pacman.x] != '#' && pacman.y > 0) pacman.y--; 
            break;
        case KEY_DOWN: 
            if (grid[pacman.y + 1][pacman.x] != '#' && pacman.y < HEIGHT - 1) pacman.y++; 
            break;
        case KEY_LEFT: 
            if (grid[pacman.y][pacman.x - 1] != '#' && pacman.x > 0) pacman.x--; 
            break;
        case KEY_RIGHT: 
            if (grid[pacman.y][pacman.x + 1] != '#' && pacman.x < WIDTH - 1) pacman.x++; 
            break;
    }
}

void logic() {
    grid[pacman.y][pacman.x] = PACMAN;
    if (grid[pacman.y][pacman.x] == FOOD) {
        score++;
        grid[pacman.y][pacman.x] = EMPTY;
    }
    if (collision(pacman, ghost)) {
        gameOver = 1;
    }
    
    // Simple ghost movement logic
    if (ghost.x < pacman.x) ghost.x++;
    else if (ghost.x > pacman.x) ghost.x--;
    if (ghost.y < pacman.y) ghost.y++;
    else if (ghost.y > pacman.y) ghost.y--;

    grid[ghost.y][ghost.x] = GHOST;
}

int collision(Position a, Position b) {
    return (a.x == b.x && a.y == b.y);
}

void drawGameOver() {
    clear();
    mvprintw(HEIGHT / 2, WIDTH / 4, "Game Over! Your score: %d", score);
    refresh();
    getch();
}