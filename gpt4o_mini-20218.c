//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 5
#define MAX_INVENTORY 3

typedef struct {
    char name[20];
    int health;
} Enemy;

typedef struct {
    char name[20];
    int treasure;
} Room;

typedef struct {
    char name[20];
    int health;
    int treasure;
} Player;

Room rooms[MAX_ROOMS];
Player player;
Enemy enemies[2];
int currentRoom = 0;

void initializeGame() {
    strcpy(player.name, "Hero");
    player.health = 100;
    player.treasure = 0;

    strcpy(rooms[0].name, "Entrance");
    rooms[0].treasure = 10;

    strcpy(rooms[1].name, "Hallway");
    rooms[1].treasure = 20;

    strcpy(rooms[2].name, "Library");
    rooms[2].treasure = 30;

    strcpy(rooms[3].name, "Armory");
    rooms[3].treasure = 40;

    strcpy(rooms[4].name, "Treasure Room");
    rooms[4].treasure = 50;

    strcpy(enemies[0].name, "Goblin");
    enemies[0].health = 30;

    strcpy(enemies[1].name, "Troll");
    enemies[1].health = 50;

    printf("Welcome to the Dungeon Adventure!\n");
}

void displayStatus() {
    printf("\nPlayer: %s | Health: %d | Treasure: %d\n", 
           player.name, player.health, player.treasure);
    printf("Current Room: %s\n", rooms[currentRoom].name);
    printf("Treasure in Room: %d\n", rooms[currentRoom].treasure);
}

void moveToRoom(int roomIndex) {
    if (roomIndex >= 0 && roomIndex < MAX_ROOMS) {
        currentRoom = roomIndex;
    } else {
        printf("You can't go that way!\n");
    }
}

void collectTreasure() {
    player.treasure += rooms[currentRoom].treasure;
    rooms[currentRoom].treasure = 0;
    printf("You collected treasure! Total treasure: %d\n", player.treasure);
}

void encounterEnemy() {
    int enemyIndex = rand() % 2; // Random enemy
    Enemy enemy = enemies[enemyIndex];
    printf("A wild %s appeared!\n", enemy.name);

    while (player.health > 0 && enemy.health > 0) {
        char action[10];
        printf("What will you do? (attack/run): ");
        scanf("%s", action);
        
        if (strcmp(action, "attack") == 0) {
            enemy.health -= 20; // Player deals damage
            printf("You attacked the %s! It has %d health left.\n", enemy.name, enemy.health);
            if (enemy.health > 0) {
                player.health -= 15; // Enemy attacks back
                printf("The %s attacked you! You have %d health left.\n", enemy.name, player.health);
            }
        } else if (strcmp(action, "run") == 0) {
            printf("You ran away!\n");
            return;
        } else {
            printf("Invalid action!\n");
        }
    }

    if (player.health <= 0) {
        printf("You have been defeated by the %s! Game over.\n", enemy.name);
        exit(0);
    } else {
        printf("You defeated the %s!\n", enemy.name);
    }
}

void gameLoop() {
    char command[20];
    while (player.health > 0) {
        displayStatus();
        printf("What do you want to do? (move [roomnum], collect, fight, exit): ");
        scanf("%s", command);

        if (strcmp(command, "move") == 0) {
            int roomNum;
            scanf("%d", &roomNum);
            moveToRoom(roomNum);
        } else if (strcmp(command, "collect") == 0) {
            collectTreasure();
        } else if (strcmp(command, "fight") == 0) {
            encounterEnemy();
        } else if (strcmp(command, "exit") == 0) {
            printf("Thanks for playing!\n");
            exit(0);
        } else {
            printf("Invalid command!\n");
        }
    }
}

int main() {
    srand(time(0));
    initializeGame();
    gameLoop();
    return 0;
}