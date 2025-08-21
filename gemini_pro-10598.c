//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the haunted house
#define ROOMS 10
#define MAX_ITEMS 5

// Define the player
#define PLAYER_HEALTH 100

// Define the items
#define ITEM_HEALTH 20
#define ITEM_DAMAGE 10

// Create the haunted house
char house[ROOMS][MAX_ITEMS];

// Create the player
struct player {
    int health;
    int damage;
    int x;
    int y;
};
struct player player;

// Initialize the haunted house
void init_house() {
    for (int i = 0; i < ROOMS; i++) {
        for (int j = 0; j < MAX_ITEMS; j++) {
            house[i][j] = 0;
        }
    }

    // Place the player in the first room
    player.x = 0;
    player.y = 0;
}

// Generate a random item
int generate_item() {
    int item = rand() % 2;

    // Return the item
    return item;
}

// Place an item in the haunted house
void place_item(int x, int y, int item) {
    house[x][y] = item;
}

// Move the player
void move_player(int dx, int dy) {
    // Check if the player is moving out of bounds
    if (player.x + dx < 0 || player.x + dx >= ROOMS || player.y + dy < 0 || player.y + dy >= MAX_ITEMS) {
        return;
    }

    // Move the player
    player.x += dx;
    player.y += dy;
}

// Get the item at the player's current location
int get_item() {
    return house[player.x][player.y];
}

// Use the item
void use_item(int item) {
    switch (item) {
        case ITEM_HEALTH:
            player.health += ITEM_HEALTH;
            break;
        case ITEM_DAMAGE:
            player.damage += ITEM_DAMAGE;
            break;
    }
}

// Main game loop
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the haunted house
    init_house();

    // Place some items in the haunted house
    for (int i = 0; i < 10; i++) {
        int x = rand() % ROOMS;
        int y = rand() % MAX_ITEMS;
        int item = generate_item();
        place_item(x, y, item);
    }

    // Game loop
    while (player.health > 0) {
        // Get the player's input
        char input = getchar();

        // Move the player
        switch (input) {
            case 'w':
                move_player(0, -1);
                break;
            case 'a':
                move_player(-1, 0);
                break;
            case 's':
                move_player(0, 1);
                break;
            case 'd':
                move_player(1, 0);
                break;
        }

        // Get the item at the player's current location
        int item = get_item();

        // Use the item
        use_item(item);

        // Check if the player has won
        if (player.x == ROOMS - 1 && player.y == MAX_ITEMS - 1) {
            printf("You win!\n");
            break;
        }
    }

    // Game over
    if (player.health <= 0) {
        printf("You lose!\n");
    }

    return 0;
}