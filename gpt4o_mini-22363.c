//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INVENTORY 5
#define MAX_MONSTERS 3

typedef struct {
    char name[50];
    int health;
    int attack;
} Monster;

typedef struct {
    char name[50];
    int health;
    int attack;
} Player;

typedef struct {
    char name[50];
    int health;
    Monster monsters[MAX_MONSTERS];
    int numMonsters;
} Room;

typedef struct {
    Room **rooms;
    int numRooms;
} Dungeon;

void initPlayer(Player *player) {
    strcpy(player->name, "Hero");
    player->health = 100;
    player->attack = 10;
}

void initMonster(Monster *monster, const char *name, int health, int attack) {
    strcpy(monster->name, name);
    monster->health = health;
    monster->attack = attack;
}

void initRoom(Room *room, const char *name) {
    strcpy(room->name, name);
    room->health = 100;
    room->numMonsters = 0;
}

void addMonsterToRoom(Room *room, Monster monster) {
    if (room->numMonsters < MAX_MONSTERS) {
        room->monsters[room->numMonsters++] = monster;
    }
}

void printRoom(Room *room) {
    printf("You are in the %s\n", room->name);
    printf("Monsters in this room:\n");
    for (int i = 0; i < room->numMonsters; i++) {
        printf("- %s (Health: %d, Attack: %d)\n", room->monsters[i].name, room->monsters[i].health, room->monsters[i].attack);
    }
}

void printPlayerStats(Player *player) {
    printf("Player: %s (Health: %d, Attack: %d)\n", player->name, player->health, player->attack);
}

void fight(Player *player, Monster *monster) {
    while (player->health > 0 && monster->health > 0) {
        // Player attacks monster
        monster->health -= player->attack;
        printf("%s attacks %s for %d damage!\n", player->name, monster->name, player->attack);
        
        // Check if monster is defeated
        if (monster->health <= 0) {
            printf("%s has been defeated!\n", monster->name);
            return;
        }

        // Monster attacks player
        player->health -= monster->attack;
        printf("%s attacks %s for %d damage!\n", monster->name, player->name, monster->attack);
        
        // Check if player is defeated
        if (player->health <= 0) {
            printf("%s has been defeated!\n", player->name);
            return;
        }
        
        printPlayerStats(player);
    }
}

int main() {
    srand(time(0));
    Player player;
    initPlayer(&player);

    // Creating the dungeon and its rooms
    Dungeon dungeon;
    dungeon.numRooms = 3;
    dungeon.rooms = malloc(sizeof(Room*) * dungeon.numRooms);
    
    for (int i = 0; i < dungeon.numRooms; i++) {
        dungeon.rooms[i] = malloc(sizeof(Room));
        char roomName[50];
        sprintf(roomName, "Room %d", i + 1);
        initRoom(dungeon.rooms[i], roomName);
    }

    // Creating monsters and adding them to rooms
    Monster goblin;
    initMonster(&goblin, "Goblin", 30, 5);
    addMonsterToRoom(dungeon.rooms[0], goblin);

    Monster orc;
    initMonster(&orc, "Orc", 50, 10);
    addMonsterToRoom(dungeon.rooms[1], orc);

    Monster dragon;
    initMonster(&dragon, "Dragon", 80, 15);
    addMonsterToRoom(dungeon.rooms[2], dragon);

    // Exploring the dungeon
    int currentRoom = 0;
    char command[20];

    while (1) {
        printRoom(dungeon.rooms[currentRoom]);
        printPlayerStats(&player);

        printf("Enter your command (fight, move, exit): ");
        scanf("%s", command);

        if (strcmp(command, "fight") == 0) {
            if (dungeon.rooms[currentRoom]->numMonsters > 0) {
                fight(&player, &dungeon.rooms[currentRoom]->monsters[0]);
                dungeon.rooms[currentRoom]->numMonsters--; // Remove the monster after the fight
            } else {
                printf("No monsters in this room to fight!\n");
            }
        } else if (strcmp(command, "move") == 0) {
            if (currentRoom < dungeon.numRooms - 1) {
                currentRoom++;
                printf("You move to the next room.\n");
            } else {
                printf("You have reached the end of the dungeon.\n");
            }
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the game. Goodbye!\n");
            break;
        } else {
            printf("Invalid command. Try again.\n");
        }

        // Check if player is still alive
        if (player.health <= 0) {
            printf("Game over!\n");
            break;
        }
    }

    // Freeing allocated memory
    for (int i = 0; i < dungeon.numRooms; i++) {
        free(dungeon.rooms[i]);
    }
    free(dungeon.rooms);

    return 0;
}