//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define NUM_TREASURES 5
#define NUM_ENEMIES 3

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position pos;
    char icon;
} Entity;

char dungeon[HEIGHT][WIDTH];
Entity player;
Entity treasures[NUM_TREASURES];
Entity enemies[NUM_ENEMIES];

void initialize_dungeon() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            dungeon[i][j] = '.';
        }
    }
}

void place_entity(Entity *entity, char icon) {
    do {
        entity->pos.x = rand() % WIDTH;
        entity->pos.y = rand() % HEIGHT;
    } while (dungeon[entity->pos.y][entity->pos.x] != '.'); // Ensure it doesn't overlap
    entity->icon = icon;
    dungeon[entity->pos.y][entity->pos.x] = icon;
}

void print_dungeon() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == player.pos.y && j == player.pos.x) {
                printf("@ ");
            } else {
                printf("%c ", dungeon[i][j]);
            }
        }
        printf("\n");
    }
}

void move_player(int dx, int dy) {
    int new_x = player.pos.x + dx;
    int new_y = player.pos.y + dy;

    if (new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT) {
        if (dungeon[new_y][new_x] == 'T') {
            printf("You found a treasure!\n");
            // Remove treasure from the dungeon
            dungeon[new_y][new_x] = '.';
        } else if (dungeon[new_y][new_x] == 'E') {
            printf("You encountered an enemy!\n");
            // Handle enemy encounter (simple for now)
        }
        player.pos.x = new_x;
        player.pos.y = new_y;
        print_dungeon();
    }
}

int main() {
    srand(time(NULL));
    player.pos.x = WIDTH / 2;
    player.pos.y = HEIGHT / 2;

    initialize_dungeon();

    for (int i = 0; i < NUM_TREASURES; i++) {
        place_entity(&treasures[i], 'T');
    }
    for (int i = 0; i < NUM_ENEMIES; i++) {
        place_entity(&enemies[i], 'E');
    }

    print_dungeon();

    char input;
    while (1) {
        printf("Enter direction (WASD) to move or Q to quit: ");
        scanf(" %c", &input);

        if (input == 'q' || input == 'Q') {
            printf("Thank you for playing!\n");
            break;
        } else if (input == 'w' || input == 'W') {
            move_player(0, -1);
        } else if (input == 's' || input == 'S') {
            move_player(0, 1);
        } else if (input == 'a' || input == 'A') {
            move_player(-1, 0);
        } else if (input == 'd' || input == 'D') {
            move_player(1, 0);
        } else {
            printf("Invalid input!\n");
        }
    }

    return 0;
}