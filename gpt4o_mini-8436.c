//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ncurses.h>
#include <time.h>

#define WALL 'X'
#define SPACE ' '
#define PACMAN 'C'
#define GHOST 'G'
#define DOT '.'

int player_x, player_y;
int ghost_x, ghost_y;
int score = 0;
int game_running = 1;

void init_game();
void draw();
void update_position(char input);
void spawn_ghost();
void check_collision();
void end_game();

int main() {
    char input;
    srand(time(0));

    initscr();            // Start ncurses mode
    noecho();             // Don't echo input
    cbreak();             // Disable line buffering
    keypad(stdscr, TRUE); // Enable arrow keys
    curs_set(0);          // Hide the cursor

    init_game();
    
    while (game_running) {
        draw();
        input = getch(); // Get user input
        update_position(input);
        spawn_ghost();
        check_collision();
        sleep(1); // Control game speed
    }
    
    end_game();
    return 0;
}

void init_game() {
    player_x = 1;
    player_y = 1;
    ghost_x = 4;
    ghost_y = 4;
    score = 0;

    // Draw initial game board
    clear();
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (i == 0 || i == 9 || j == 0 || j == 9) {
                mvaddch(i, j, WALL);
            } else {
                mvaddch(i, j, DOT);
            }
        }
    }
}

void draw() {
    clear();
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (i == 0 || i == 9 || j == 0 || j == 9) {
                mvaddch(i, j, WALL);
            } else {
                mvaddch(i, j, DOT);
            }
        }
    }
    mvaddch(player_y, player_x, PACMAN);
    mvaddch(ghost_y, ghost_x, GHOST);
    mvprintw(11, 0, "Score: %d", score);
    refresh();
}

void update_position(char input) {
    int new_x = player_x;
    int new_y = player_y;

    switch (input) {
        case KEY_UP:    new_y--; break;
        case KEY_DOWN:  new_y++; break;
        case KEY_LEFT:  new_x--; break;
        case KEY_RIGHT: new_x++; break;
    }
    
    // Check for walls
    if (new_x > 0 && new_x < 9 && new_y > 0 && new_y < 9) {
        player_x = new_x;
        player_y = new_y;
    }

    // Eat the dot
    if (mvwinch(stdscr, player_y, player_x) == DOT) {
        score += 10;
    }
}

void spawn_ghost() {
    // Simple ghost movement logic
    if (player_x < ghost_x) ghost_x--;
    if (player_x > ghost_x) ghost_x++;
    if (player_y < ghost_y) ghost_y--;
    if (player_y > ghost_y) ghost_y++;
}

void check_collision() {
    if (player_x == ghost_x && player_y == ghost_y) {
        game_running = 0; // End game on collision with ghost
    }
}

void end_game() {
    clear();
    mvprintw(5, 5, "Game Over! Your score: %d", score);
    refresh();
    sleep(3);
    endwin(); // End ncurses mode
}