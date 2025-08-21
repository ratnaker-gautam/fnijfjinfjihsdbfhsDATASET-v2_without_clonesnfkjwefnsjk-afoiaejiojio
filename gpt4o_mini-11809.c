//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define NUM_TILES 50

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position position;
    char icon;
} Entity;

char map[HEIGHT][WIDTH];

void initialize_map() {
    for(int y = 0; y < HEIGHT; y++) {
        for(int x = 0; x < WIDTH; x++) {
            map[y][x] = ' ';
        }
    }
}

void generate_tiles() {
    for(int i = 0; i < NUM_TILES; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;

        if(map[y][x] == ' ') {
            map[y][x] = '#'; // Wall
        }
    }
}

void print_map(Entity *player) {
    system("clear");
    for(int y = 0; y < HEIGHT; y++) {
        for(int x = 0; x < WIDTH; x++) {
            if(y == player->position.y && x == player->position.x) {
                printf("%c", player->icon);
            } else {
                printf("%c", map[y][x]);
            }
        }
        printf("\n");
    }
}

void move_player(Entity *player, int dx, int dy) {
    int new_x = player->position.x + dx;
    int new_y = player->position.y + dy;

    if(new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT && map[new_y][new_x] == ' ') {
        player->position.x = new_x;
        player->position.y = new_y;
    }
}

void handle_input(Entity *player) {
    char input;
    if (read(STDIN_FILENO, &input, 1) > 0) {
        switch(input) {
            case 'w': move_player(player, 0, -1); break; // Up
            case 's': move_player(player, 0, 1); break;  // Down
            case 'a': move_player(player, -1, 0); break; // Left
            case 'd': move_player(player, 1, 0); break;  // Right
        }
    }
}

int main() {
    srand(time(NULL));
    Entity player = {{1, 1}, '@'};
    initialize_map();
    generate_tiles();

    while(1) {
        print_map(&player);
        handle_input(&player);
        usleep(100000); // Delay for smoother input
    }

    return 0;
}