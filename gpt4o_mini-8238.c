//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ncurses.h>

#define WIDTH 20
#define HEIGHT 10

char map[HEIGHT][WIDTH] = {
    "####################",
    "#......#..........#",
    "#.####.#.########.#",
    "#......#..........#",
    "#.##.####.##.###.#",
    "#.................#",
    "####.###########.#",
    "#............#...#",
    "####################",
};

int player_x = 1;
int player_y = 1;
int score = 0;

void draw() {
    clear();
    for(int y = 0; y < HEIGHT; y++) {
        for(int x = 0; x < WIDTH; x++) {
            if (y == player_y && x == player_x) {
                printw("P"); // Draw player
            } else {
                printw("%c", map[y][x]);
            }
        }
        printw("\n");
    }
    printw("Score: %d\n", score);
    refresh();
}

void move_player(int delta_y, int delta_x) {
    int new_y = player_y + delta_y;
    int new_x = player_x + delta_x;
    if (map[new_y][new_x] != '#') {
        player_y = new_y;
        player_x = new_x;
        if (map[new_y][new_x] == '.') {
            score++;
            map[new_y][new_x] = ' '; // Remove dot
        }
    }
}

int main() {
    initscr();            // Start ncurses mode
    noecho();            // Don't echo pressed keys
    cbreak();            // Disable line buffering
    keypad(stdscr, TRUE); // Enable arrow keys

    draw();

    while (1) {
        int ch = getch();
        switch (ch) {
            case KEY_UP: move_player(-1, 0); break;
            case KEY_DOWN: move_player(1, 0); break;
            case KEY_LEFT: move_player(0, -1); break;
            case KEY_RIGHT: move_player(0, 1); break;
            case 'q': // Quit game
                endwin(); // End ncurses mode
                return 0;
        }
        draw();
    }

    endwin(); // End ncurses mode
    return 0;
}