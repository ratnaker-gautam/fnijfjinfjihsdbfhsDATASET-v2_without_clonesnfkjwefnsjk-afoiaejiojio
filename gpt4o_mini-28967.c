//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define NUM_ROOMS 5
#define MAX_ROOM_SIZE 5

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    int health;
} Player;

typedef struct {
    Position pos;
    int health;
} Monster;

typedef struct {
    Position pos;
    int width;
    int height;
} Room;

char grid[HEIGHT][WIDTH];
Player player;
Monster monsters[10];
Room rooms[NUM_ROOMS];

void initialize_grid() {
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            grid[i][j] = '#'; // Wall character
}

void place_rooms() {
    for (int i = 0; i < NUM_ROOMS; i++) {
        int room_width = rand() % MAX_ROOM_SIZE + 1;
        int room_height = rand() % MAX_ROOM_SIZE + 1;
        int start_x = rand() % (WIDTH - room_width - 1) + 1;
        int start_y = rand() % (HEIGHT - room_height - 1) + 1;

        rooms[i].pos.x = start_x;
        rooms[i].pos.y = start_y;
        rooms[i].width = room_width;
        rooms[i].height = room_height;

        for (int y = start_y; y < start_y + room_height; y++)
            for (int x = start_x; x < start_x + room_width; x++)
                grid[y][x] = '.'; // Floor character
    }
}

void place_player() {
    player.pos.x = rand() % (WIDTH - 2) + 1;
    player.pos.y = rand() % (HEIGHT - 2) + 1;
    grid[player.pos.y][player.pos.x] = 'P'; // Player character
}

void place_monsters() {
    for (int i = 0; i < 5; i++) {
        int x, y;

        do {
            x = rand() % (WIDTH - 2) + 1;
            y = rand() % (HEIGHT - 2) + 1;
        } while (grid[y][x] != '.');

        monsters[i].pos.x = x;
        monsters[i].pos.y = y;
        monsters[i].health = 2;
        grid[y][x] = 'M'; // Monster character
    }
}

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++)
            printf("%c", grid[i][j]);
        printf("\n");
    }
}

void move_player(int dx, int dy) {
    int new_x = player.pos.x + dx;
    int new_y = player.pos.y + dy;

    if (grid[new_y][new_x] == '.') { // Check if move is valid
        grid[player.pos.y][player.pos.x] = '.'; // Leave current position
        player.pos.x = new_x;
        player.pos.y = new_y;
        grid[player.pos.y][player.pos.x] = 'P'; // Place player in new position
    } else if (grid[new_y][new_x] == 'M') {
        printf("You encountered a monster! Fight!\n");
        // Basic fight logic can be added here
    }
}

int main() {
    srand(time(NULL));
    initialize_grid();
    place_rooms();
    place_player();
    place_monsters();
    
    char command;
    while (1) {
        print_grid();
        printf("Move (WASD): ");
        scanf(" %c", &command);

        switch (command) {
            case 'w': move_player(0, -1); break; // Up
            case 's': move_player(0, 1); break;  // Down
            case 'a': move_player(-1, 0); break; // Left
            case 'd': move_player(1, 0); break;  // Right
            default: printf("Invalid input! Use WASD keys.\n");
        }
    }

    return 0;
}