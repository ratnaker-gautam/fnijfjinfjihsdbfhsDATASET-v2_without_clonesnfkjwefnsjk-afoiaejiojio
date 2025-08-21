//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ncurses.h>

#define WIDTH 20
#define HEIGHT 10
#define TOTAL_GHOSTS 3

char maze[HEIGHT][WIDTH] = {
    "####################",
    "#........#........#",
    "#.######.#.######.#",
    "#.#..............#",
    "#.#####.#####.###.#",
    "#.....P....#.....#",
    "###.###.###.###.#.#",
    "#...........#....#",
    "#.#####.#####.##.#",
    "#......#..........#",
    "####################"
};

int pac_x, pac_y;
int ghost_x[TOTAL_GHOSTS], ghost_y[TOTAL_GHOSTS];
int score = 0;
int isGameOver = 0;

// Romeo and Juliet - A Tale of Pac-Man
void display_maze() {
    clear();
    for (int r = 0; r < HEIGHT; r++) {
        for (int c = 0; c < WIDTH; c++) {
            if (r == pac_y && c == pac_x) {
                printw("P");
            } else if (maze[r][c] == '#') {
                printw("#");
            } else if (maze[r][c] == '.') {
                printw(".");
            } else {
                int ghost_found = 0;
                for (int g = 0; g < TOTAL_GHOSTS; g++) {
                    if (r == ghost_y[g] && c == ghost_x[g]) {
                        printw("G");
                        ghost_found = 1;
                        break;
                    }
                }
                if (!ghost_found) {
                    printw(" ");
                }
            }
        }
        printw("\n");
    }
    printw("Score: %d\n", score);
    printw("Flee, dear Romeo, for ghosts are near!\n");
}

void setup_ghosts() {
    for (int g = 0; g < TOTAL_GHOSTS; g++) {
        ghost_x[g] = rand() % (WIDTH - 2) + 1;
        ghost_y[g] = rand() % (HEIGHT - 2) + 1;
    }
}

void move_ghosts() {
    for (int g = 0; g < TOTAL_GHOSTS; g++) {
        int dir = rand() % 4;
        int new_x = ghost_x[g];
        int new_y = ghost_y[g];

        if (dir == 0 && maze[new_y - 1][new_x] != '#') new_y--; // Up
        else if (dir == 1 && maze[new_y + 1][new_x] != '#') new_y++; // Down
        else if (dir == 2 && maze[new_y][new_x - 1] != '#') new_x--; // Left
        else if (dir == 3 && maze[new_y][new_x + 1] != '#') new_x++; // Right

        ghost_x[g] = new_x;
        ghost_y[g] = new_y;
    }
}

void check_collision() {
    for (int g = 0; g < TOTAL_GHOSTS; g++) {
        if (pac_x == ghost_x[g] && pac_y == ghost_y[g]) {
            isGameOver = 1;
        }
    }
}

void consume_dot() {
    if (maze[pac_y][pac_x] == '.') {
        maze[pac_y][pac_x] = ' ';
        score++;
    }
}

void process_input() {
    int ch = getch();
    if (ch == 'q') {
        isGameOver = 1; // Quitting the game
    } else if (ch == KEY_UP && maze[pac_y - 1][pac_x] != '#') {
        pac_y--;
    } else if (ch == KEY_DOWN && maze[pac_y + 1][pac_x] != '#') {
        pac_y++;
    } else if (ch == KEY_LEFT && maze[pac_y][pac_x - 1] != '#') {
        pac_x--;
    } else if (ch == KEY_RIGHT && maze[pac_y][pac_x + 1] != '#') {
        pac_x++;
    }
}

int main() {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);

    pac_x = 1; pac_y = 1;
    setup_ghosts();

    while (!isGameOver) {
        consume_dot();
        check_collision();
        move_ghosts();
        display_maze();
        process_input();
        usleep(200000);
    }

    endwin();
    printf("Alas! The game has ended, dear Romeo! Your score was: %d\n", score);
    
    return 0;
}