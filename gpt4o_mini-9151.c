//GPT-4o-mini DATASET v1.0 Category: Game ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 5
#define MAX_TREASURES 3
#define MAX_MONSTERS 3

typedef struct {
    char name[30];
    int value;
} Treasure;

typedef struct {
    char name[30];
    int health;
} Monster;

typedef struct {
    char name[30];
    Treasure treasures[MAX_TREASURES];
    Monster monster;
    int isVisited;
} Room;

// Function prototypes
void initializeRooms(Room rooms[]);
void displayRoom(Room *room);
int encounterMonster(Monster *monster);
void collectTreasure(Room *room);

int main() {
    Room rooms[MAX_ROOMS];
    int currentRoom = 0;
    char command[10];

    srand(time(0)); // seed for random numbers
    initializeRooms(rooms);

    printf("Welcome to the Dungeon Adventure!\n");
    while(1) {
        displayRoom(&rooms[currentRoom]);
        
        printf("Enter a command (explore, treasure, exit): ");
        scanf("%s", command);

        if (strcmp(command, "explore") == 0) {
            currentRoom = (currentRoom + 1) % MAX_ROOMS; // Move to the next room
            rooms[currentRoom].isVisited = 1;
        }
        else if (strcmp(command, "treasure") == 0) {
            collectTreasure(&rooms[currentRoom]);
        }
        else if (strcmp(command, "exit") == 0) {
            printf("Thanks for playing! Goodbye!\n");
            break;
        }
        else {
            printf("Unknown command!\n");
        }

        if (rooms[currentRoom].monster.health > 0) {
            if (encounterMonster(&rooms[currentRoom].monster)) {
                printf("You defeated the monster in the room!\n");
                rooms[currentRoom].monster.health = 0; // Monster defeated
            } else {
                printf("You were defeated by the monster! Game Over!\n");
                break;
            }
        }
    }

    return 0;
}

void initializeRooms(Room rooms[]) {
    strcpy(rooms[0].name, "Hall of Mirrors");
    rooms[0].monster.health = 0; // No monster
    rooms[0].isVisited = 0;

    strcpy(rooms[1].name, "Treasure Cavern");
    rooms[1].monster.health = 30; // Monster present
    strcpy(rooms[1].monster.name, "Goblin");
    rooms[1].isVisited = 0;

    strcpy(rooms[2].name, "Spooky Library");
    rooms[2].monster.health = 50; // Monster present
    strcpy(rooms[2].monster.name, "Specter");
    rooms[2].isVisited = 0;

    strcpy(rooms[3].name, "Ancient Tomb");
    rooms[3].monster.health = 40; // Monster present
    strcpy(rooms[3].monster.name, "Zombie");
    rooms[3].isVisited = 0;

    strcpy(rooms[4].name, "Crystal Chamber");
    rooms[4].monster.health = 0; // No monster
    rooms[4].isVisited = 0;

    // Adding treasures to rooms
    for (int i = 0; i < MAX_ROOMS; i++) {
        for (int j = 0; j < MAX_TREASURES; j++) {
            sprintf(rooms[i].treasures[j].name, "Treasure %d", j + 1);
            rooms[i].treasures[j].value = (rand() % 100) + 1; // Random value
        }
    }
}

void displayRoom(Room *room) {
    printf("\nYou are in the %s.\n", room->name);
    if (room->monster.health > 0) {
        printf("A wild %s appears! It has %d health.\n", room->monster.name, room->monster.health);
    } else {
        printf("This room is empty, but it holds treasures.\n");
    }
}

int encounterMonster(Monster *monster) {
    int playerAttack = (rand() % 20) + 1;
    monster->health -= playerAttack;
    printf("You attacked the %s for %d damage.\n", monster->name, playerAttack);
    if (monster->health > 0) {
        int monsterAttack = (rand() % 15) + 1;
        printf("The %s attacks you for %d damage!\n", monster->name, monsterAttack);
        // Simulated player health can be included for more complexity
        return 0; // Player lost
    }
    return 1; // Monster defeated
}

void collectTreasure(Room *room) {
    if (room->isVisited) {
        printf("You found the following treasures in the %s:\n", room->name);
        for (int i = 0; i < MAX_TREASURES; i++) {
            printf("- %s (Value: %d)\n", room->treasures[i].name, room->treasures[i].value);
        }
    } else {
        printf("You must explore the room first before finding treasures!\n");
    }
}