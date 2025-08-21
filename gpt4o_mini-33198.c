//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 9
#define MAX_MONSTERS 3
#define MAX_TREASURES 5

typedef struct {
    char name[20];
    int treasure;
} Monster;

typedef struct {
    char description[100];
    int treasure;
    int visited;
} Room;

Room rooms[MAX_ROOMS];
Monster monsters[MAX_MONSTERS];
int currentRoom = 0;
int playerTreasure = 0;

void initializeRooms() {
    strcpy(rooms[0].description, "You are in a dimly lit cave.");
    rooms[0].treasure = 10;
    rooms[0].visited = 0;

    strcpy(rooms[1].description, "You find yourself in a lush forest clearing.");
    rooms[1].treasure = 20;
    rooms[1].visited = 0;

    strcpy(rooms[2].description, "You are standing on a rocky ledge, with a waterfall nearby.");
    rooms[2].treasure = 30;
    rooms[2].visited = 0;

    strcpy(rooms[3].description, "You entered a room full of glittering gold.");
    rooms[3].treasure = 40;
    rooms[3].visited = 0;

    strcpy(rooms[4].description, "This room has ancient paintings on the walls.");
    rooms[4].treasure = 0;
    rooms[4].visited = 0;

    strcpy(rooms[5].description, "You are in a dark room, feeling a chilling breeze.");
    rooms[5].treasure = 25;
    rooms[5].visited = 0;

    strcpy(rooms[6].description, "You are in a small room with a hidden chest.");
    rooms[6].treasure = 35;
    rooms[6].visited = 0;

    strcpy(rooms[7].description, "You stumbled into a room that smells of sulfur.");
    rooms[7].treasure = 0;
    rooms[7].visited = 0;

    strcpy(rooms[8].description, "This room is empty, you feel uneasy.");
    rooms[8].treasure = 15;
    rooms[8].visited = 0;
}

void initializeMonsters() {
    for (int i = 0; i < MAX_MONSTERS; i++) {
        sprintf(monsters[i].name, "Monster %d", i + 1);
        monsters[i].treasure = rand() % 50 + 1; // Random monster treasure between 1 and 50
    }
}

void displayCurrentRoom() {
    printf("\n%s\n", rooms[currentRoom].description);
    if (!rooms[currentRoom].visited) {
        printf("You found %d treasure!\n", rooms[currentRoom].treasure);
        playerTreasure += rooms[currentRoom].treasure;
        rooms[currentRoom].visited = 1;
    }
    printf("Total Treasure: %d\n", playerTreasure);
}

void moveRoom(int newRoom) {
    if (newRoom >= 0 && newRoom < MAX_ROOMS) {
        currentRoom = newRoom;
        displayCurrentRoom();
    } else {
        printf("You cannot go that way!\n");
    }
}

void encounterMonsters() {
    if (rand() % 2 == 0) { // 50% chance of encountering a monster
        int monsterIndex = rand() % MAX_MONSTERS;
        printf("You encountered a %s! It has %d treasure.\n", monsters[monsterIndex].name, monsters[monsterIndex].treasure);
        printf("You can attempt to steal its treasure or escape!\n");

        char action[10];
        printf("Enter 'steal' to steal or 'escape' to run away: ");
        scanf("%s", action);
        
        if (strcmp(action, "steal") == 0) {
            printf("You successfully stole %d treasure!\n", monsters[monsterIndex].treasure);
            playerTreasure += monsters[monsterIndex].treasure;
        } else {
            printf("You escaped safely!\n");
        }
        printf("Total Treasure: %d\n", playerTreasure);
    }
}

int main() {
    srand(time(0));
    initializeRooms();
    initializeMonsters();

    printf("Welcome to the Dungeon Adventure!\n");
    displayCurrentRoom();

    char command[10];
    while (1) {
        printf("\nEnter command (north, south, east, west, exit): ");
        scanf("%s", command);

        if (strcmp(command, "north") == 0) moveRoom((currentRoom + 1) % MAX_ROOMS);
        else if (strcmp(command, "south") == 0) moveRoom((currentRoom + 2) % MAX_ROOMS);
        else if (strcmp(command, "east") == 0) moveRoom((currentRoom + 3) % MAX_ROOMS);
        else if (strcmp(command, "west") == 0) moveRoom((currentRoom + 4) % MAX_ROOMS);
        else if (strcmp(command, "exit") == 0) {
            printf("Exiting the game. You collected %d treasure!\n", playerTreasure);
            break;
        } else {
            printf("Invalid command!\n");
        }
        encounterMonsters();
    }

    return 0;
}