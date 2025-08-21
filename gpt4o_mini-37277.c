//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_ROOMS 5
#define ROOM_WIDTH 5
#define ROOM_HEIGHT 4

char dungeon[HEIGHT][WIDTH];
int player_x, player_y;

void initialize_dungeon() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            dungeon[y][x] = '#'; // Initialize all with walls
        }
    }
}

void generate_room(int room_x, int room_y) {
    for (int y = 0; y < ROOM_HEIGHT; y++) {
        for (int x = 0; x < ROOM_WIDTH; x++) {
            if (y + room_y < HEIGHT && x + room_x < WIDTH) {
                dungeon[y + room_y][x + room_x] = '.'; // Create room floor
            }
        }
    }
}

void place_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        int room_x = rand() % (WIDTH - ROOM_WIDTH - 1);
        int room_y = rand() % (HEIGHT - ROOM_HEIGHT - 1);
        generate_room(room_x, room_y);
    }
}

void initialize_player() {
    player_x = 1;
    player_y = 1;
    dungeon[player_y][player_x] = '@'; // Player is represented with '@'
}

void display_dungeon() {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(dungeon[y][x]);
        }
        putchar('\n');
    }
}

void move_player(int dx, int dy) {
    int new_x = player_x + dx;
    int new_y = player_y + dy;

    if (new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT && dungeon[new_y][new_x] != '#') {
        dungeon[player_y][player_x] = '.'; // Leave the previous position
        player_x = new_x;
        player_y = new_y;
        dungeon[player_y][player_x] = '@'; // Update the new player position
    }
}

int main() {
    srand(time(NULL));
    initialize_dungeon();
    place_rooms();
    initialize_player();

    char command;

    while (1) {
        display_dungeon();

        printf("Use W/A/S/D to move (W=up, A=left, S=down, D=right), Q to quit: ");
        command = getchar();
        getchar(); // Consume newline

        if (command == 'Q' || command == 'q') break;
        else if (command == 'W' || command == 'w') move_player(0, -1);
        else if (command == 'A' || command == 'a') move_player(-1, 0);
        else if (command == 'S' || command == 's') move_player(0, 1);
        else if (command == 'D' || command == 'd') move_player(1, 0);
    }

    return 0;
}