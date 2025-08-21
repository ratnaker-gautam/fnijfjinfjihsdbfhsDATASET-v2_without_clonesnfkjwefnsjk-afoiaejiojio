//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_ROOMS 5
#define ROOM_MIN_SIZE 3
#define ROOM_MAX_SIZE 6

char dungeon[HEIGHT][WIDTH];
int player_x, player_y;

typedef struct {
    int x, y;
} Room;

Room rooms[MAX_ROOMS];

void initialize_dungeon() {
    for (int y = 0; y < HEIGHT; y++)
        for (int x = 0; x < WIDTH; x++)
            dungeon[y][x] = '#'; // wall
    
    for (int i = 0; i < MAX_ROOMS; i++) {
        int w = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
        int h = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
        
        int x = rand() % (WIDTH - w - 1) + 1;
        int y = rand() % (HEIGHT - h - 1) + 1;

        // Create room
        for (int dy = 0; dy < h; dy++)
            for (int dx = 0; dx < w; dx++)
                dungeon[y + dy][x + dx] = '.';

        rooms[i].x = x + w / 2;
        rooms[i].y = y + h / 2;
    }
}

void place_player() {
    player_x = rand() % WIDTH;
    player_y = rand() % HEIGHT;
    while(dungeon[player_y][player_x] != '.') {
        player_x = rand() % WIDTH;
        player_y = rand() % HEIGHT;
    }
    dungeon[player_y][player_x] = '@';
}

void display_dungeon() {
    system("clear"); // Clear the terminal screen
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++)
            putchar(dungeon[y][x]);
        putchar('\n');
    }
}

void move_player(int dx, int dy) {
    int new_x = player_x + dx;
    int new_y = player_y + dy;

    if (dungeon[new_y][new_x] == '.') {
        dungeon[player_y][player_x] = '.'; // Leave the old position
        player_x = new_x;
        player_y = new_y;
        dungeon[player_y][player_x] = '@'; // New position
    }
    else if (dungeon[new_y][new_x] == '#') {
        printf("You hit a wall!\n");
        sleep(1);
    }
}

int main() {
    srand(time(NULL));
    initialize_dungeon();
    place_player();

    char command;
    while (1) {
        display_dungeon();
        printf("Use WASD to move: ");
        scanf(" %c", &command);

        switch (command) {
            case 'w': move_player(0, -1); break; // Up
            case 's': move_player(0, 1); break; // Down
            case 'a': move_player(-1, 0); break; // Left
            case 'd': move_player(1, 0); break; // Right
            default: printf("Invalid command! Use 'WASD'.\n"); break;
        }
    }

    return 0;
}