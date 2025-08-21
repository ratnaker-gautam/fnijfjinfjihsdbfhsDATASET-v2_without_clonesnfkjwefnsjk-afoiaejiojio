//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 10
#define ROOM_WIDTH 8
#define ROOM_HEIGHT 6
#define DUNGEON_WIDTH 50
#define DUNGEON_HEIGHT 20

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position position;
    int width, height;
} Room;

char dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH];
Room rooms[MAX_ROOMS];
int room_count = 0;

void initialize_dungeon() {
    for (int i = 0; i < DUNGEON_HEIGHT; i++) {
        for (int j = 0; j < DUNGEON_WIDTH; j++) {
            dungeon[i][j] = '#';  // Wall
        }
    }
}

int can_place_room(int x, int y) {
    if (x < 0 || y < 0 || x + ROOM_WIDTH >= DUNGEON_WIDTH || y + ROOM_HEIGHT >= DUNGEON_HEIGHT)
        return 0;

    for (int i = 0; i < ROOM_HEIGHT; i++) {
        for (int j = 0; j < ROOM_WIDTH; j++) {
            if (dungeon[y + i][x + j] != '#')
                return 0;
        }
    }
    return 1;
}

void place_room(int x, int y) {
    for (int i = 0; i < ROOM_HEIGHT; i++) {
        for (int j = 0; j < ROOM_WIDTH; j++) {
            dungeon[y + i][x + j] = '.';  // Floor
        }
    }
    rooms[room_count++] = (Room){{x, y}, ROOM_WIDTH, ROOM_HEIGHT};
}

void generate_dungeon() {
    srand(time(NULL));
    while (room_count < MAX_ROOMS) {
        int x = rand() % (DUNGEON_WIDTH - ROOM_WIDTH - 1);
        int y = rand() % (DUNGEON_HEIGHT - ROOM_HEIGHT - 1);
        if (can_place_room(x, y)) {
            place_room(x, y);
        }
    }
}

void display_dungeon() {
    for (int i = 0; i < DUNGEON_HEIGHT; i++) {
        for (int j = 0; j < DUNGEON_WIDTH; j++) {
            putchar(dungeon[i][j]);
        }
        putchar('\n');
    }
}

int main() {
    Position player = {1, 1};  // Start player inside the first room
    initialize_dungeon();
    generate_dungeon();
    dungeon[player.y][player.x] = '@';  // Place player in the dungeon

    char command;
    do {
        system("clear");  // Clear the screen
        display_dungeon();
        printf("Use WASD to move (Q to quit): ");
        command = getchar();
        getchar(); // consume the newline character
        
        // Move player
        dungeon[player.y][player.x] = '.'; // Set previous position to floor

        switch (command) {
            case 'w': if (dungeon[player.y - 1][player.x] == '.') player.y--; break;
            case 's': if (dungeon[player.y + 1][player.x] == '.') player.y++; break;
            case 'a': if (dungeon[player.y][player.x - 1] == '.') player.x--; break;
            case 'd': if (dungeon[player.y][player.x + 1] == '.') player.x++; break;
            case 'q': break; // Quit
            default: printf("Invalid command!\n"); break;
        }
        
        dungeon[player.y][player.x] = '@';  // Update player position
    } while (command != 'q');

    printf("Thanks for playing!\n");
    return 0;
}