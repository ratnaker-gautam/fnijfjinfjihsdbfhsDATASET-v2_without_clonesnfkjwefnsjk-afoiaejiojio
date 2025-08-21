//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: satisfied
#include <ncurses.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
} Ghost;

char maze[HEIGHT][WIDTH] = {
    "###################",
    "#........#.......#",
    "#.#####..#..#####.#",
    "#.#   #.......# #.#",
    "#.# #.#####.### #.#",
    "#.# #.#...#...# #.#",
    "#.# #.# ### #.# #.#",
    "#.#   #     # #.#.#",
    "#.#####.#####.###.#",
    "###################"
};

void initialize_game(Player *player, Ghost *ghost) {
    player->x = 1;
    player->y = 1;
    ghost->x = 8;
    ghost->y = 5;
}

void draw_maze(Player player, Ghost ghost) {
    clear();
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            if (i == player.y && j == player.x) {
                printw("P"); // Player
            } else if (i == ghost.y && j == ghost.x) {
                printw("G"); // Ghost
            } else {
                printw("%c", maze[i][j]);
            }
        }
        printw("\n");
    }
    refresh();
}

void move_player(Player *player, int ch) {
    int new_x = player->x;
    int new_y = player->y;

    switch(ch) {
        case KEY_UP:
            new_y = player->y - 1;
            break;
        case KEY_DOWN:
            new_y = player->y + 1;
            break;
        case KEY_LEFT:
            new_x = player->x - 1;
            break;
        case KEY_RIGHT:
            new_x = player->x + 1;
            break;
    }

    if (maze[new_y][new_x] != '#') {  // Check for walls
        player->x = new_x;
        player->y = new_y;
    }
}

void move_ghost(Ghost *ghost, Player player) {
    if (ghost->x < player.x) ghost->x++;
    else if (ghost->x > player.x) ghost->x--;

    if (ghost->y < player.y) ghost->y++;
    else if (ghost->y > player.y) ghost->y--;
}

int main() {
    Player player;
    Ghost ghost;
    
    initscr(); // Start curses mode
    noecho(); // Don't echo pressed keys
    cbreak(); // Disable line buffering
    keypad(stdscr, TRUE);
    curs_set(0); // Hide cursor

    srand(time(NULL));
    initialize_game(&player, &ghost);

    while (1) {
        draw_maze(player, ghost);

        int ch = getch();
        if (ch == 'q') break; // Quit the game

        move_player(&player, ch);
        move_ghost(&ghost, player);
        
        // Check for game over (if player meets ghost)
        if (player.x == ghost.x && player.y == ghost.y) {
            clear();
            printw("Game Over! You were caught by the ghost!\n");
            printw("Press any key to exit...");
            getch();
            break;
        }

        usleep(100000); // Control the speed of the game
    }

    endwin(); // End curses mode
    return 0;
}