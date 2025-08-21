//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10

char map[HEIGHT][WIDTH + 1] = {
    "####################",
    "#                  #",
    "#    ##      ##    #",
    "#                  #",
    "#  ##            ## #",
    "#                  #",
    "######  ######     #",
    "#                  #",
    "#      #######     #",
    "####################"
};

int pacman_x = 1, pacman_y = 1;
int score = 0;

void initialize();
void draw();
void input();
void logic();
void cleanup();

int main() {
    initialize();
    while(1) {
        draw();
        input();
        logic();
        usleep(100000); // Sleep for a while
    }
    cleanup();
    return 0;
}

void initialize() {
    initscr(); 
    noecho(); 
    cbreak(); 
    keypad(stdscr, TRUE);
    curs_set(0); 
    start_color(); 
    init_pair(1, COLOR_YELLOW, COLOR_BLACK); 
    init_pair(2, COLOR_WHITE, COLOR_BLACK); 
    init_pair(3, COLOR_CYAN, COLOR_BLACK);
}

void draw() {
    clear();
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            if (map[i][j] == '#') {
                attron(COLOR_WHITE);
            } else {
                attron(COLOR_YELLOW);
                if (pacman_x == j && pacman_y == i) {
                    printw("O");
                    attron(COLOR_YELLOW);
                } else if (map[i][j] == ' ') {
                    printw(" ");
                }
                continue;
            }
            printw("%c", map[i][j]);
        }
        printw("\n");
    }
    attron(COLOR_CYAN);
    printw("Score: %d\n", score);
    attroff(COLOR_WHITE);
}

void input() {
    keypad(stdscr, TRUE);
    halfdelay(1); 
    int ch = getch();
    switch(ch) {
        case KEY_UP:
            if(map[pacman_y-1][pacman_x] != '#') {
                pacman_y--;
            }
            break;
        case KEY_DOWN:
            if(map[pacman_y+1][pacman_x] != '#') {
                pacman_y++;
            }
            break;
        case KEY_LEFT:
            if(map[pacman_y][pacman_x-1] != '#') {
                pacman_x--;
            }
            break;
        case KEY_RIGHT:
            if(map[pacman_y][pacman_x+1] != '#') {
                pacman_x++;
            }
            break;
        case 'q':
            cleanup();
            exit(0);
    }
}

void logic() {
    if (map[pacman_y][pacman_x] == ' ') {
        map[pacman_y][pacman_x] = '.';
        score++;
    }
}

void cleanup() {
    endwin();
}