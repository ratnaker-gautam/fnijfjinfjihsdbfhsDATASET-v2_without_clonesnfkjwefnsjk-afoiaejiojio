//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define NUM_MONSTERS 5
#define NUM_ITEMS 3
#define MAX_ROOMS 5

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    char symbol;
    bool alive;
} Entity;

typedef struct {
    int room_num;
    Position position;
    bool has_item;
} Room;

Entity player;
Entity monsters[NUM_MONSTERS];
Room rooms[MAX_ROOMS];

void initializePlayer() {
    player.pos.x = MAP_WIDTH / 2;
    player.pos.y = MAP_HEIGHT / 2;
    player.symbol = '@';
    player.alive = true;
}

void initializeMonsters() {
    srand(time(NULL));
    for(int i = 0; i < NUM_MONSTERS; i++) {
        monsters[i].pos.x = rand() % MAP_WIDTH;
        monsters[i].pos.y = rand() % MAP_HEIGHT;
        monsters[i].symbol = 'M';
        monsters[i].alive = true;
    }
}

void createRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room_num = i + 1;
        rooms[i].position.x = rand() % (MAP_WIDTH - 1) + 1;
        rooms[i].position.y = rand() % (MAP_HEIGHT - 1) + 1;
        rooms[i].has_item = (rand() % 2) == 0; // 50% chance to have item
    }
}

void drawMap() {
    system("clear"); // Clear the terminal (works in UNIX-like systems)
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            bool printed = false;

            if (x == player.pos.x && y == player.pos.y) {
                putchar(player.symbol);
                printed = true;
            }

            for (int i = 0; i < NUM_MONSTERS; i++) {
                if (monsters[i].alive && monsters[i].pos.x == x && monsters[i].pos.y == y) {
                    putchar(monsters[i].symbol);
                    printed = true;
                    break;
                }
            }

            if (!printed) {
                bool room_found = false;
                for (int i = 0; i < MAX_ROOMS; i++) {
                    if (rooms[i].position.x == x && rooms[i].position.y == y) {
                        putchar(rooms[i].has_item ? 'I' : '.');
                        room_found = true;
                        break;
                    }
                }
                if (!room_found) putchar('.');
            }
        }
        putchar('\n');
    }
}

void movePlayer(int dx, int dy) {
    int new_x = player.pos.x + dx;
    int new_y = player.pos.y + dy;

    if (new_x >= 0 && new_x < MAP_WIDTH && new_y >= 0 && new_y < MAP_HEIGHT) {
        player.pos.x = new_x;
        player.pos.y = new_y;

        // Check for interactions
        for (int i = 0; i < NUM_MONSTERS; i++) {
            if (monsters[i].alive && monsters[i].pos.x == player.pos.x && monsters[i].pos.y == player.pos.y) {
                printf("You encounter a monster! It attacks you!\n");
                player.alive = false; // For simplicity, player dies on encounter
                return;
            }
        }

        for (int i = 0; i < MAX_ROOMS; i++) {
            if (rooms[i].position.x == player.pos.x && rooms[i].position.y == player.pos.y) {
                if (rooms[i].has_item) {
                    printf("You found an item in room %d!\n", rooms[i].room_num);
                    rooms[i].has_item = false; // Item picked
                } else {
                    printf("This room is empty.\n");
                }
                return;
            }
        }
    }
}

int main() {
    char command;
    initializePlayer();
    initializeMonsters();
    createRooms();

    while (player.alive) {
        drawMap();
        printf("Use WASD to move (W=up, A=left, S=down, D=right). Q to quit.\n");
        scanf(" %c", &command);

        switch (command) {
            case 'W':
            case 'w':
                movePlayer(0, -1);
                break;
            case 'A':
            case 'a':
                movePlayer(-1, 0);
                break;
            case 'S':
            case 's':
                movePlayer(0, 1);
                break;
            case 'D':
            case 'd':
                movePlayer(1, 0);
                break;
            case 'Q':
            case 'q':
                player.alive = false; // End game
                break;
            default:
                printf("Invalid command.\n");
                break;
        }
    }

    printf("You have died. Game Over!\n");
    return 0;
}