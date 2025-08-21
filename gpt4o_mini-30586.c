//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 40
#define HEIGHT 20
#define MAX_ROOMS 10
#define ROOM_MIN_SIZE 3
#define ROOM_MAX_SIZE 7

char map[HEIGHT][WIDTH];
int player_x, player_y;

typedef struct {
    int x, y, width, height;
} Room;

Room rooms[MAX_ROOMS];
int room_count = 0;

void initialize_map() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            map[y][x] = '#';  // Wall
        }
    }
}

void print_map() {
    system("clear");  // Clear the console (works in Linux)
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == player_x && y == player_y) {
                printf("P");  // Player location
            } else {
                printf("%c", map[y][x]);
            }
        }
        printf("\n");
    }
}

bool is_area_free(int x, int y, int width, int height) {
    for (int dy = 0; dy < height; dy++) {
        for (int dx = 0; dx < width; dx++) {
            if (map[y + dy][x + dx] != '#') {
                return false;  // Area is not free
            }
        }
    }
    return true;
}

void place_room(int x, int y, int width, int height) {
    for (int dy = 0; dy < height; dy++) {
        for (int dx = 0; dx < width; dx++) {
            map[y + dy][x + dx] = '.';  // Floor
        }
    }
}

void create_room() {
    int width = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
    int height = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
    int x = rand() % (WIDTH - width - 1) + 1;
    int y = rand() % (HEIGHT - height - 1) + 1;

    if (is_area_free(x, y, width, height)) {
        place_room(x, y, width, height);
        rooms[room_count++] = (Room){x, y, width, height};
    }
}

void create_dungeon() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        create_room();
    }
}

void move_player(char direction) {
    switch (direction) {
        case 'w': if (player_y > 0 && map[player_y - 1][player_x] != '#') player_y--; break; // Up
        case 's': if (player_y < HEIGHT - 1 && map[player_y + 1][player_x] != '#') player_y++; break; // Down
        case 'a': if (player_x > 0 && map[player_y][player_x - 1] != '#') player_x--; break; // Left
        case 'd': if (player_x < WIDTH - 1 && map[player_y][player_x + 1] != '#') player_x++; break; // Right
    }
}

int main() {
    srand(time(NULL));
    initialize_map();
    create_dungeon();
    player_x = WIDTH / 2;
    player_y = HEIGHT / 2;

    char input;
    while (true) {
        print_map();
        printf("\nMove (w/a/s/d to move, q to quit): ");
        input = getchar();
        getchar();  // Consume newline

        if (input == 'q') {
            break;  // Quit the game
        }

        move_player(input);
    }

    return 0;
}