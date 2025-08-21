//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: post-apocalyptic
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>

// Global constants
#define MAP_WIDTH 80
#define MAP_HEIGHT 25
#define MAX_ITEMS 10

// Character types
#define CHAR_PLAYER 0
#define CHAR_ZOMBIE 1
#define CHAR_ITEM 2

// Item types
#define ITEM_HEALTH 0
#define ITEM_AMMO 1

// Structure to represent a character
typedef struct {
    int type;
    int x;
    int y;
    int health;
    int ammo;
} Character;

// Structure to represent an item
typedef struct {
    int type;
    int x;
    int y;
} Item;

// Function to initialize the game map
void initMap(char map[MAP_HEIGHT][MAP_WIDTH]) {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            map[i][j] = ' ';
        }
    }
}

// Function to generate a random character
Character generateCharacter(int type) {
    Character character;
    character.type = type;
    character.x = rand() % MAP_WIDTH;
    character.y = rand() % MAP_HEIGHT;
    character.health = 100;
    character.ammo = 10;
    return character;
}

// Function to generate a random item
Item generateItem(int type) {
    Item item;
    item.type = type;
    item.x = rand() % MAP_WIDTH;
    item.y = rand() % MAP_HEIGHT;
    return item;
}

// Function to draw the game map
void drawMap(char map[MAP_HEIGHT][MAP_WIDTH], Character player, Character zombies[10], Item items[10]) {
    // Clear the screen
    system("clear");

    // Draw the map
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            if (player.x == j && player.y == i) {
                map[i][j] = '@';
            } else {
                for (int k = 0; k < 10; k++) {
                    if (zombies[k].x == j && zombies[k].y == i) {
                        map[i][j] = 'Z';
                    }
                }
                for (int k = 0; k < 10; k++) {
                    if (items[k].x == j && items[k].y == i) {
                        if (items[k].type == ITEM_HEALTH) {
                            map[i][j] = '+';
                        } else if (items[k].type == ITEM_AMMO) {
                            map[i][j] = '*';
                        }
                    }
                }
            }
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

// Function to handle player input
void handleInput(Character *player) {
    char input;
    scanf(" %c", &input);

    switch (input) {
        case 'w':
            player->y--;
            break;
        case 's':
            player->y++;
            break;
        case 'a':
            player->x--;
            break;
        case 'd':
            player->x++;
            break;
        case 'f':
            // Fire a bullet
            player->ammo--;
            break;
    }
}

// Function to update the game state
void updateGame(Character *player, Character zombies[10], Item items[10]) {
    // Move the zombies
    for (int i = 0; i < 10; i++) {
        if (zombies[i].health > 0) {
            int dx = player->x - zombies[i].x;
            int dy = player->y - zombies[i].y;
            if (abs(dx) > abs(dy)) {
                if (dx > 0) {
                    zombies[i].x++;
                } else {
                    zombies[i].x--;
                }
            } else {
                if (dy > 0) {
                    zombies[i].y++;
                } else {
                    zombies[i].y--;
                }
            }

            // Check if the zombie has reached the player
            if (zombies[i].x == player->x && zombies[i].y == player->y) {
                player->health -= 10;
            }
        }
    }

    // Collect items
    for (int i = 0; i < 10; i++) {
        if (items[i].type != -1 && player->x == items[i].x && player->y == items[i].y) {
            if (items[i].type == ITEM_HEALTH) {
                player->health += 20;
            } else if (items[i].type == ITEM_AMMO) {
                player->ammo += 10;
            }
            items[i].type = -1;
        }
    }

    // Check if the player has died
    if (player->health <= 0) {
        printf("You have died!\n");
        exit(0);
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the game map
    char map[MAP_HEIGHT][MAP_WIDTH];
    initMap(map);

    // Create the player character
    Character player = generateCharacter(CHAR_PLAYER);

    // Create the zombie characters
    Character zombies[10];
    for (int i = 0; i < 10; i++) {
        zombies[i] = generateCharacter(CHAR_ZOMBIE);
    }

    // Create the item characters
    Item items[10];
    for (int i = 0; i < 10; i++) {
        items[i] = generateItem(rand() % 2);
    }

    // Main game loop
    while (1) {
        // Draw the game map
        drawMap(map, player, zombies, items);

        // Handle player input
        handleInput(&player);

        // Update the game state
        updateGame(&player, zombies, items);
    }

    return 0;
}