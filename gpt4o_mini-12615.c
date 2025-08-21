//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define NUM_ROOMS 5
#define ROOM_WIDTH 5
#define ROOM_HEIGHT 4

typedef struct {
    int x;
    int y;
} Player;

typedef struct {
    int x;
    int y;
} Room;

char map[MAP_HEIGHT][MAP_WIDTH];
Player player;
Room rooms[NUM_ROOMS];

void initialize_map() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            map[i][j] = '#'; // Wall
        }
    }
}

void generate_rooms() {
    for (int i = 0; i < NUM_ROOMS; i++) {
        rooms[i].x = rand() % (MAP_WIDTH - ROOM_WIDTH - 1) + 1;
        rooms[i].y = rand() % (MAP_HEIGHT - ROOM_HEIGHT - 1) + 1;
        for (int j = 0; j < ROOM_HEIGHT; j++) {
            for (int k = 0; k < ROOM_WIDTH; k++) {
                map[rooms[i].y + j][rooms[i].x + k] = '.'; // Room floor
            }
        }
    }
}

void place_player() {
    player.x = rand() % (MAP_WIDTH - 2) + 1;
    player.y = rand() % (MAP_HEIGHT - 2) + 1;
    map[player.y][player.x] = '@'; // Player symbol
}

void draw_map() {
    system("clear"); // Clear the console for Linux systems
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

void move_player(char direction) {
    map[player.y][player.x] = '.'; // Clear current position
    if (direction == 'w' && player.y > 0 && map[player.y - 1][player.x] != '#') {
        player.y--;
    } else if (direction == 's' && player.y < MAP_HEIGHT - 1 && map[player.y + 1][player.x] != '#') {
        player.y++;
    } else if (direction == 'a' && player.x > 0 && map[player.y][player.x - 1] != '#') {
        player.x--;
    } else if (direction == 'd' && player.x < MAP_WIDTH - 1 && map[player.y][player.x + 1] != '#') {
        player.x++;
    }
    map[player.y][player.x] = '@'; // Set new position
}

int main() {
    srand(time(NULL)); // Seed for randomness
    initialize_map();
    generate_rooms();
    place_player();

    char input;
    while (1) {
        draw_map();
        printf("Move (w/a/s/d to move, q to quit): ");
        input = getchar();
        getchar(); // To consume the newline character
        if (input == 'q') {
            break;
        }
        move_player(input);
    }

    return 0;
}