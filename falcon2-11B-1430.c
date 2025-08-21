//Falcon2-11B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <math.h>

// Game constants
#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 25
#define MAX_ROOMS 1000
#define MAX_ROOM_SIZE 20
#define MAX_ITEMS 20
#define MAX_ITEM_VALUES 10
#define MAX_PLAYERS 1

// Global variables
int currentRoom = 0;
int rooms[MAX_ROOMS];
int playerPosition[2];
int playerDirection[2];
int playerHealth = 100;
int playerMana = 100;
int playerExperience = 0;

int items[MAX_ITEMS];
int itemValues[MAX_ITEM_VALUES];

int getRandomInt(int min, int max) {
    return rand() % (max - min + 1) + min;
}

void initRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i] = getRandomInt(1, 20);
    }
}

void initItems() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i] = getRandomInt(1, MAX_ITEM_VALUES);
    }
}

void initPlayer() {
    playerPosition[0] = getRandomInt(1, SCREEN_WIDTH);
    playerPosition[1] = getRandomInt(1, SCREEN_HEIGHT);
    playerDirection[0] = 0;
    playerDirection[1] = 0;
}

void movePlayer() {
    int x = playerPosition[0] + playerDirection[0];
    int y = playerPosition[1] + playerDirection[1];

    if (x < 0 || x > SCREEN_WIDTH - 1 || y < 0 || y > SCREEN_HEIGHT - 1) {
        printf("Invalid movement\n");
        return;
    }

    playerPosition[0] = x;
    playerPosition[1] = y;
}

void updatePlayerHealth(int damage) {
    if (playerHealth - damage < 0) {
        playerHealth = 0;
    } else {
        playerHealth -= damage;
    }
}

void updatePlayerMana(int manaCost) {
    if (playerMana - manaCost < 0) {
        playerMana = 0;
    } else {
        playerMana -= manaCost;
    }
}

void displayPlayerStatus() {
    printf("Player Health: %d\n", playerHealth);
    printf("Player Mana: %d\n", playerMana);
    printf("Player Experience: %d\n", playerExperience);
}

int main() {
    srand(time(NULL));

    initRooms();
    initItems();
    initPlayer();

    while (true) {
        displayPlayerStatus();

        int key = getchar();

        if (key == 'q') {
            break;
        } else if (key == 'w' || key == 'a' || key =='s' || key == 'd') {
            movePlayer();
        } else if (key == 'h' || key == 'j' || key == 'k' || key == 'l') {
            playerDirection[0] = key == 'h'? -1 : 1;
            playerDirection[1] = key == 'j'? -1 : 1;
        } else if (key == 'i' || key == 'o' || key == 'p' || key == 'u') {
            playerDirection[1] = key == 'i'? -1 : 1;
            playerDirection[0] = key == 'o'? -1 : 1;
        }

        int room = rooms[currentRoom];
        int item = items[getRandomInt(0, MAX_ITEMS - 1)];
        int value = itemValues[getRandomInt(0, MAX_ITEM_VALUES - 1)];

        printf("Room: %d\n", room);
        printf("Item: %d\n", item);
        printf("Value: %d\n", value);

        if (key == 'g') {
            updatePlayerHealth(value);
            printf("Health Updated: %d\n", playerHealth);
        }

        if (key == 'e') {
            updatePlayerMana(value);
            printf("Mana Updated: %d\n", playerMana);
        }
    }

    return 0;
}