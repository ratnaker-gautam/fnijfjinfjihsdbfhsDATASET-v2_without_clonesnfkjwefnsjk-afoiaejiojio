//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define PLAYER 'P'
#define WALL '#'
#define EMPTY '.'
#define TREASURE 'T'

typedef struct {
    int x;
    int y;
} Position;

char dungeon[HEIGHT][WIDTH];
Position player;

void initialize_dungeon() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (rand() % 10 < 2) {
                dungeon[y][x] = WALL; // 20% walls
            } else {
                dungeon[y][x] = EMPTY; // 80% empty space
            }
        }
    }
    // Place player at start position
    player.x = 1;
    player.y = 1;
    dungeon[player.y][player.x] = PLAYER;
    // Place treasure randomly
    int treasure_x, treasure_y;
    do {
        treasure_x = rand() % WIDTH;
        treasure_y = rand() % HEIGHT;
    } while (dungeon[treasure_y][treasure_x] != EMPTY);
    dungeon[treasure_y][treasure_x] = TREASURE;
}

void print_dungeon() {
    printf("\n");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(dungeon[y][x]);
        }
        putchar('\n');
    }
}

void move_player(int dx, int dy) {
    int new_x = player.x + dx;
    int new_y = player.y + dy;
    if (new_x < 0 || new_x >= WIDTH || new_y < 0 || new_y >= HEIGHT) 
        return; // Prevent moving out of bounds
    if (dungeon[new_y][new_x] == WALL) 
        return; // Can't move through walls
    if (dungeon[new_y][new_x] == TREASURE) {
        printf("Congratulations! You found the treasure!\n");
        exit(0);
    }
    dungeon[player.y][player.x] = EMPTY; // Clear previous position
    player.x = new_x;
    player.y = new_y;
    dungeon[player.y][player.x] = PLAYER; // Update new position
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    initialize_dungeon();
    
    while (1) {
        print_dungeon();
        char input;
        printf("Move (WASD): ");
        scanf(" %c", &input);
        
        switch (input) {
            case 'w': move_player(0, -1); break; // Up
            case 'a': move_player(-1, 0); break; // Left
            case 's': move_player(0, 1); break; // Down
            case 'd': move_player(1, 0); break; // Right
            default: printf("Invalid input! Use W, A, S, D.\n");
        }

        usleep(100000); // Slow down the game loop
    }

    return 0;
}