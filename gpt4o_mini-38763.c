//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define GHOST_COUNT 2

char maze[HEIGHT][WIDTH + 1] = {
    "####################",
    "#......#..........#",
    "#.######.######.###",
    "#......#..........#",
    "####.#####.#######.#",
    "#........#........#",
    "#.######.##.#####.#",
    "#......#..........#",
    "####################",
};

int player_x = 1;
int player_y = 1;
int ghost_positions[GHOST_COUNT][2] = {{8,5}, {6,10}};
int score = 0;

void draw_maze() {
    for (int y = 0; y < HEIGHT; y++) {
        mvprintw(y, 0, maze[y]);
    }
}

void move_ghosts() {
    for (int i = 0; i < GHOST_COUNT; i++) {
        int x = ghost_positions[i][0];
        int y = ghost_positions[i][1];
        
        // Simple random movement logic for ghosts
        int direction = rand() % 4;
        if (direction == 0 && maze[x-1][y] != '#') ghost_positions[i][0]--; // Up
        else if (direction == 1 && maze[x+1][y] != '#') ghost_positions[i][0]++; // Down
        else if (direction == 2 && maze[x][y-1] != '#') ghost_positions[i][1]--; // Left
        else if (direction == 3 && maze[x][y+1] != '#') ghost_positions[i][1]++; // Right
    }
}

int check_collision() {
    for (int i = 0; i < GHOST_COUNT; i++) {
        if (player_x == ghost_positions[i][1] && player_y == ghost_positions[i][0]) {
            return 1; // Collision detected
        }
    }
    return 0;
}

void update_player_position(int new_x, int new_y) {
    if (maze[new_y][new_x] != '#') {
        player_x = new_x;
        player_y = new_y;

        if (maze[player_y][player_x] == '.') {
            maze[player_y][player_x] = ' ';
            score += 10;
        }
    }
}

int main() {
    srand(time(NULL));
    initscr();
    noecho();
    cbreak();
    nodelay(stdscr, TRUE);
    keypad(stdscr, TRUE);

    while (1) {
        clear();
        draw_maze();

        // Draw player and ghosts
        mvaddch(player_y, player_x, 'P');
        for (int i = 0; i < GHOST_COUNT; i++) {
            mvaddch(ghost_positions[i][0], ghost_positions[i][1], 'G');
        }

        mvprintw(HEIGHT + 1, 0, "Score: %d", score);
        refresh();

        int ch = getch();
        switch (ch) {
            case KEY_UP: update_player_position(player_x, player_y - 1); break;
            case KEY_DOWN: update_player_position(player_x, player_y + 1); break;
            case KEY_LEFT: update_player_position(player_x - 1, player_y); break;
            case KEY_RIGHT: update_player_position(player_x + 1, player_y); break;
            case 'q': endwin(); return 0; // Quit the game
        }

        move_ghosts();
        if (check_collision()) {
            mvprintw(HEIGHT + 2, 0, "Game Over! Final Score: %d", score);
            refresh();
            sleep(2);
            break;
        }

        usleep(200000); // Slow down the game
    }

    endwin();
    return 0;
}