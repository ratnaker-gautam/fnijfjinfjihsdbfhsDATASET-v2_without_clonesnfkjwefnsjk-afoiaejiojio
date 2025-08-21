//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAP_WIDTH 10
#define MAP_HEIGHT 10
#define MAX_ITEMS 10
#define MAX_NAME_LENGTH 20
#define NUM_ENCOUNTERS 4

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[100];
} Item;

typedef struct {
    char name[MAX_NAME_LENGTH];
    char catchphrase[100];
} Character;

typedef struct {
    int playerX;
    int playerY;
    Item items[MAX_ITEMS];
    int itemCount;
    Character encounters[NUM_ENCOUNTERS];
} Game;

void initializeGame(Game *game) {
    game->playerX = MAP_WIDTH / 2;
    game->playerY = MAP_HEIGHT / 2;
    game->itemCount = 0;

    // Fill items
    strcpy(game->items[0].name, "Dreamy Apple");
    strcpy(game->items[0].description, "An apple that whispers secrets.");
    
    strcpy(game->items[1].name, "Cloudy Shoes");
    strcpy(game->items[1].description, "Shoes made of clouds, perfect for floating.");
    
    strcpy(game->items[2].name, "Eternal Hourglass");
    strcpy(game->items[2].description, "Time flows backwards through this hourglass.");

    // Fill encounters
    strcpy(game->encounters[0].name, "Cheshire Cat");
    strcpy(game->encounters[0].catchphrase, "We're all mad here!");
    
    strcpy(game->encounters[1].name, "Sleepy Sloth");
    strcpy(game->encounters[1].catchphrase, "Time is a fluid, slippery thing.");
    
    strcpy(game->encounters[2].name, "Bouncing Bunny");
    strcpy(game->encounters[2].catchphrase, "Hop into the unknown!");
    
    strcpy(game->encounters[3].name, "Singing Cactus");
    strcpy(game->encounters[3].catchphrase, "Prickly but melodic!");
}

void displayMap(Game *game) {
    printf("You are in a surreal landscape, where reality bends like light.\n");
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (x == game->playerX && y == game->playerY) {
                printf(" P "); // Player Position
            } else {
                printf(" * "); // Empty space
            }
        }
        printf("\n");
    }
    printf("You can see the following items:\n");
    for (int i = 0; i < game->itemCount; i++) {
        printf(" - %s: %s\n", game->items[i].name, game->items[i].description);
    }
    printf("\n");
}

void encounterCharacter(Game *game) {
    int encounterIndex = rand() % NUM_ENCOUNTERS;
    Character *character = &game->encounters[encounterIndex];
    printf("You encounter the %s!\n", character->name);
    printf("\"%s\"\n\n", character->catchphrase);
}

void movePlayer(Game *game, char direction) {
    switch (direction) {
        case 'w':
            if (game->playerY > 0) game->playerY--;
            break;
        case 's':
            if (game->playerY < MAP_HEIGHT - 1) game->playerY++;
            break;
        case 'a':
            if (game->playerX > 0) game->playerX--;
            break;
        case 'd':
            if (game->playerX < MAP_WIDTH - 1) game->playerX++;
            break;
        default:
            printf("Invalid direction! Use w/a/s/d.\n");
            return;
    }
    printf("You move %c.\n", direction);
    if (rand() % 2 == 0) {
        encounterCharacter(game);
    }
}

void addItem(Game *game) {
    if (game->itemCount < MAX_ITEMS) {
        strcpy(game->items[game->itemCount].name, "Mystical Potion");
        strcpy(game->items[game->itemCount].description, "A potion that changes your reality.");
        game->itemCount++;
        printf("You found a Mystical Potion!\n");
    } else {
        printf("You have too many items!\n");
    }
}

int main() {
    Game game;
    srand(time(0));
    initializeGame(&game);
    
    char input;
    while (1) {
        displayMap(&game);
        printf("Enter your move (w/a/s/d) or 'i' to add an item, 'q' to quit: ");
        scanf(" %c", &input);
        
        if (input == 'q') {
            break;
        } else if (input == 'i') {
            addItem(&game);
        } else {
            movePlayer(&game, input);
        }
    }
    
    printf("Thank you for exploring this surreal world! Goodbye!\n");
    return 0;
}