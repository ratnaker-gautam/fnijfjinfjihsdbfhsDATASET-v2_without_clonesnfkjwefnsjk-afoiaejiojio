//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ncurses.h>

#define WIDTH 20
#define HEIGHT 20
#define MAX_ROOMS 10
#define ROOM_MIN_SIZE 3
#define ROOM_MAX_SIZE 7

typedef struct {
    int x, y, width, height;
} Room;

typedef struct {
    int x, y;
} Player;

Room rooms[MAX_ROOMS];
Player player;
int map[HEIGHT][WIDTH];

void initialize() {
    srand(time(NULL));
    for (int y = 0; y < HEIGHT; y++)
        for (int x = 0; x < WIDTH; x++)
            map[y][x] = 1; // Initialize map to walls
}

int create_room(int room_index) {
    int width = ROOM_MIN_SIZE + rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1);
    int height = ROOM_MIN_SIZE + rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1);
    int x = rand() % (WIDTH - width - 1) + 1;
    int y = rand() % (HEIGHT - height - 1) + 1;

    rooms[room_index] = (Room){x, y, width, height};

    for (int i = 0; i < height; i++)
        for (int j = 0; j < width; j++)
            map[y + i][x + j] = 0; // Set room tiles to empty
    return 0;
}

void generate_dungeon() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        create_room(i);
    }
}

void draw_map() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (map[y][x] == 1) {
                mvaddch(y, x, '#'); // Wall
            } else {
                mvaddch(y, x, ' '); // Empty space
            }
        }
    }
    mvaddch(player.y, player.x, '@'); // Player
}

void move_player(int dy, int dx) {
    if (map[player.y + dy][player.x + dx] == 0) {
        player.y += dy;
        player.x += dx;
    }
}

int main() {
    initialize();
    generate_dungeon();

    player.x = 1;
    player.y = 1;

    initscr(); // Start ncurses mode
    noecho(); // Don't echo key presses
    keypad(stdscr, TRUE); // Enable arrow keys
    curs_set(0); // Invisible cursor

    while (1) {
        clear();
        draw_map();
        refresh();

        int ch = getch();
        switch (ch) {
            case KEY_UP: move_player(-1, 0); break;
            case KEY_DOWN: move_player(1, 0); break;
            case KEY_LEFT: move_player(0, -1); break;
            case KEY_RIGHT: move_player(0, 1); break;
            case 'q': endwin(); exit(0); // Quit game
        }
    }

    endwin();
    return 0;
}