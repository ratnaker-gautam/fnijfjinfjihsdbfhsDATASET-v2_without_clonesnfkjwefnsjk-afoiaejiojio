//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define PLAYER 'P'
#define WALL '#'
#define EMPTY ' '
#define NUM_ROOMS 5

typedef struct {
    int x;
    int y;
} Player;

void initialize_map(char map[HEIGHT][WIDTH]) {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            map[i][j] = EMPTY;
        }
    }
}

void generate_rooms(char map[HEIGHT][WIDTH]) {
    for(int r = 0; r < NUM_ROOMS; r++) {
        int room_width = rand() % 3 + 3; // Random width between 3 and 5
        int room_height = rand() % 3 + 3; // Random height between 3 and 5
        int room_x = rand() % (WIDTH - room_width - 1) + 1;
        int room_y = rand() % (HEIGHT - room_height - 1) + 1;

        for(int i = room_y; i < room_y + room_height; i++) {
            for(int j = room_x; j < room_x + room_width; j++) {
                map[i][j] = EMPTY;
            }
        }
    }
}

void create_walls(char map[HEIGHT][WIDTH]) {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            if (map[i][j] == EMPTY) {
                // Check surrounding cells to create walls
                if (i == 0 || j == 0 || i == HEIGHT-1 || j == WIDTH-1 || 
                   map[i-1][j] == EMPTY || map[i+1][j] == EMPTY || 
                   map[i][j-1] == EMPTY || map[i][j+1] == EMPTY) {
                    map[i][j] = WALL;
                }
            }
        }
    }
}

void place_player(char map[HEIGHT][WIDTH], Player *player) {
    do {
        player->x = rand() % (WIDTH - 2) + 1;
        player->y = rand() % (HEIGHT - 2) + 1;
    } while (map[player->y][player->x] != EMPTY);

    map[player->y][player->x] = PLAYER;
}

void print_map(char map[HEIGHT][WIDTH]) {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            putchar(map[i][j]);
        }
        putchar('\n');
    }
}

void move_player(char map[HEIGHT][WIDTH], Player *player, int dx, int dy) {
    int newX = player->x + dx;
    int newY = player->y + dy;

    if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT &&
        map[newY][newX] != WALL) {
        map[player->y][player->x] = EMPTY; // Clear old position
        player->x = newX;
        player->y = newY;
        map[player->y][player->x] = PLAYER; // Update new position
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    char map[HEIGHT][WIDTH];
    Player player;

    initialize_map(map);
    generate_rooms(map);
    create_walls(map);
    place_player(map, &player);

    char input;
    while (1) {
        print_map(map);
        printf("Use WASD to move (q to quit): ");
        input = getchar();
        getchar(); // consume newline

        switch (input) {
            case 'w': move_player(map, &player, 0, -1); break;
            case 'a': move_player(map, &player, -1, 0); break;
            case 's': move_player(map, &player, 0, 1); break;
            case 'd': move_player(map, &player, 1, 0); break;
            case 'q': return 0;
            default: printf("Invalid input!\n");
        }
    }
    return 0;
}