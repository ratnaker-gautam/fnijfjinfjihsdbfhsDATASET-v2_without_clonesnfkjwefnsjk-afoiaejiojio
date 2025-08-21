//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 10
#define MAP_HEIGHT 10
#define MAX_ROOMS 5

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    char symbol;
} Entity;

char dungeon[MAP_HEIGHT][MAP_WIDTH];
Entity player;

void initialize_dungeon() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            dungeon[y][x] = '#'; // Wall
        }
    }
}

void create_room(int startX, int startY, int width, int height) {
    for (int y = startY; y < startY + height; y++) {
        for (int x = startX; x < startX + width; x++) {
            dungeon[y][x] = '.'; // Floor
        }
    }
}

void generate_dungeon() {
    srand(time(NULL));
    for (int i = 0; i < MAX_ROOMS; i++) {
        int width = rand() % 3 + 3; // Room width between 3 and 5
        int height = rand() % 3 + 3; // Room height between 3 and 5
        int x = rand() % (MAP_WIDTH - width - 1) + 1;
        int y = rand() % (MAP_HEIGHT - height - 1) + 1;

        create_room(x, y, width, height);
    }
}

void place_player() {
    player.pos.x = 1;
    player.pos.y = 1;
    dungeon[player.pos.y][player.pos.x] = '@'; // Player Symbol
}

void display_dungeon() {
    printf("\n");
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            putchar(dungeon[y][x]);
        }
        putchar('\n');
    }
}

void move_player(int dx, int dy) {
    int newX = player.pos.x + dx;
    int newY = player.pos.y + dy;

    if (newX >= 0 && newX < MAP_WIDTH && newY >= 0 && newY < MAP_HEIGHT && dungeon[newY][newX] != '#') {
        dungeon[player.pos.y][player.pos.x] = '.'; // Leave trail
        player.pos.x = newX;
        player.pos.y = newY;
        dungeon[player.pos.y][player.pos.x] = '@'; // New player position
    } else {
        printf("Love can be hard like a wall!\n");
    }
}

void romantic_encounter() {
    printf("You've encountered a charming companion. They whisper sweet nothings...\n");
    printf("What do you say?\n1: 'You complete me!'\n2: 'Shall we dance among the stars?'\n");
    int choice;
    scanf("%d", &choice);
    if (choice == 1) {
        printf("They blush and smile back at you. Romantic sparks fly!\n");
    } else if (choice == 2) {
        printf("They take your hand. Together you dance! What a beautiful night!\n");
    } else {
        printf("They look confused but intrigued!\n");
    }
}

int main() {
    initialize_dungeon();
    generate_dungeon();
    place_player();

    char input;
    while (1) {
        display_dungeon();
        printf("\nMove with WASD (W=up, A=left, S=down, D=right, Q=quit): ");
        scanf(" %c", &input);

        switch (input) {
            case 'w': move_player(0, -1); break;
            case 'a': move_player(-1, 0); break;
            case 's': move_player(0, 1); break;
            case 'd': move_player(1, 0); break;
            case 'q': printf("Farewell, my love...\n"); return 0;
            default: printf("Oh dear, my heart can't comprehend that move.\n"); break;
        }

        // Random chance of an encounter
        if (rand() % 5 == 0) {
            romantic_encounter();
        }
    }

    return 0;
}