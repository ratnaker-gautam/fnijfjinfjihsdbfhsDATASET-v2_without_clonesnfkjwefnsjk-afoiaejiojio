//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENEMIES 5
#define MAX_ITEMS 5
#define MAX_ROOMS 10

typedef struct {
    char name[20];
    int health;
    int damage;
} Enemy;

typedef struct {
    char name[20];
    int health;
    int damage;
} Player;

typedef struct {
    char description[100];
    Enemy enemies[MAX_ENEMIES];
    int numEnemies;
} Room;

Room rooms[MAX_ROOMS];
Player player;

void setupGame();
void displayRoom(int roomIndex);
int battle(Enemy enemy);
void treasureFound();
void takeTurn(int roomIndex);
void enterRoom(int roomIndex);

int main() {
    srand(time(NULL));
    setupGame();
    printf("Welcome to the Dungeon Adventure Game!\n");
    int currentRoom = 0;

    while (player.health > 0) {
        enterRoom(currentRoom);
        takeTurn(currentRoom);
        currentRoom = (currentRoom + 1) % MAX_ROOMS; // Cycle through rooms
    }

    printf("Game Over! You have died.\n");
    return 0;
}

void setupGame() {
    strcpy(player.name, "Hero");
    player.health = 100;
    player.damage = 10;

    for (int i = 0; i < MAX_ROOMS; i++) {
        sprintf(rooms[i].description, "You are in Room %d.", i + 1);
        rooms[i].numEnemies = rand() % (MAX_ENEMIES + 1); // Random number of enemies

        for (int j = 0; j < rooms[i].numEnemies; j++) {
            sprintf(rooms[i].enemies[j].name, "Monster%d", j + 1);
            rooms[i].enemies[j].health = rand() % 50 + 30; // Monster health between 30 and 80
            rooms[i].enemies[j].damage = rand() % 10 + 5; // Monster damage between 5 and 15
        }
    }
}

void displayRoom(int roomIndex) {
    printf("%s\n", rooms[roomIndex].description);
    
    if (rooms[roomIndex].numEnemies > 0) {
        printf("Enemies in the room:\n");
        for (int i = 0; i < rooms[roomIndex].numEnemies; i++) {
            printf("%s (Health: %d)\n", rooms[roomIndex].enemies[i].name, rooms[roomIndex].enemies[i].health);
        }
    } else {
        printf("This room is empty. You found a treasure!\n");
        treasureFound();
    }
}

int battle(Enemy enemy) {
    printf("You encounter a %s!\n", enemy.name);
    printf("It has %d health and deals %d damage.\n", enemy.health, enemy.damage);

    while (enemy.health > 0 && player.health > 0) {
        enemy.health -= player.damage;
        printf("You dealt %d damage. %s now has %d health.\n", player.damage, enemy.name, enemy.health);

        if (enemy.health > 0) {
            player.health -= enemy.damage;
            printf("The enemy dealt %d damage. You now have %d health.\n", enemy.damage, player.health);
        }
    }

    if (player.health > 0) {
        printf("You defeated the %s!\n", enemy.name);
        return 1; // Player wins
    } else {
        return 0; // Player loses
    }
}

void treasureFound() {
    printf("You found a treasure! Your health is restored by 20 points.\n");
    player.health += 20;
    if (player.health > 100) {
        player.health = 100; // Cap health at 100
    }
}

void takeTurn(int roomIndex) {
    char choice;
    printf("What would you like to do? (E: Explore, F: Fight, Q: Quit): ");
    scanf(" %c", &choice);

    switch (choice) {
        case 'E':
        case 'e':
            displayRoom(roomIndex);
            break;

        case 'F':
        case 'f':
            for (int i = 0; i < rooms[roomIndex].numEnemies; i++) {
                if (battle(rooms[roomIndex].enemies[i]) == 0) {
                    return; // Player loses
                }
            }
            rooms[roomIndex].numEnemies = 0; // All enemies defeated
            printf("You cleared the room!\n");
            break;

        case 'Q':
        case 'q':
            player.health = 0; // End game
            break;

        default:
            printf("Invalid choice! Try again.\n");
            break;
    }
}

void enterRoom(int roomIndex) {
    printf("\n");
    displayRoom(roomIndex);
}