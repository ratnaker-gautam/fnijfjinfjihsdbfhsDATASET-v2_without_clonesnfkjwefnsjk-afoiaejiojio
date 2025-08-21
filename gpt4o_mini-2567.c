//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: Donald Knuth
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define PACMAN_CHAR 'P'
#define GHOST_CHAR 'G'
#define FOOD_CHAR '.'

typedef struct {
    int x, y;
} Position;

void initialise_game(Position *pacman, Position *ghost, char map[HEIGHT][WIDTH]) {
    pacman->x = 1;
    pacman->y = 1;
    ghost->x = WIDTH - 2;
    ghost->y = HEIGHT - 2;
    
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            map[i][j] = (i % 2 == 0 && j % 2 == 0) ? FOOD_CHAR : ' ';
    
    map[pacman->y][pacman->x] = PACMAN_CHAR;
    map[ghost->y][ghost->x] = GHOST_CHAR;
}

void draw_map(char map[HEIGHT][WIDTH]) {
    clear();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            mvaddch(i, j, map[i][j]);
        }
    }
    refresh();
}

void move_pacman(Position *pacman, char direction, char map[HEIGHT][WIDTH]) {
    int new_x = pacman->x, new_y = pacman->y;
    
    if (direction == 'w') new_y--;  // Up
    else if (direction == 's') new_y++;  // Down
    else if (direction == 'a') new_x--;  // Left
    else if (direction == 'd') new_x++;  // Right

    if (new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT) {
        if (map[new_y][new_x] == FOOD_CHAR) {
            map[new_y][new_x] = ' ';
        }
        map[pacman->y][pacman->x] = ' ';
        pacman->x = new_x;
        pacman->y = new_y;
        map[pacman->y][pacman->x] = PACMAN_CHAR;
    }
}

void move_ghost(Position *ghost) {
    int direction = rand() % 4;
    int new_x = ghost->x, new_y = ghost->y;

    if (direction == 0) new_y--;  // Up
    else if (direction == 1) new_y++;  // Down
    else if (direction == 2) new_x--;  // Left
    else if (direction == 3) new_x++;  // Right

    if (new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT) {
        ghost->x = new_x;
        ghost->y = new_y;
    }
}

void game_loop() {
    Position pacman, ghost;
    char map[HEIGHT][WIDTH];
    char input;

    srand(time(0));
    initialise_game(&pacman, &ghost, map);

    while (1) {
        draw_map(map);
        input = getch();

        if (input == 'q') break; // Quit the game
        move_pacman(&pacman, input, map);
        move_ghost(&ghost);

        // Place ghost after moving
        map[ghost.y][ghost.x] = GHOST_CHAR;

        // Check for collision
        if (pacman.x == ghost.x && pacman.y == ghost.y) {
            mvprintw(HEIGHT, 0, "Game Over! You were caught by the ghost!");
            refresh();
            getch();
            break;
        }
    }
}

int main() {
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE); 

    game_loop();

    endwin();
    return 0;
}