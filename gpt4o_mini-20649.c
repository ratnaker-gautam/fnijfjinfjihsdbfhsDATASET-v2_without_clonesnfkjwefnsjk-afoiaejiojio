//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_MONSTERS 5
#define MAX_TREASURES 5

typedef enum { MONSTER, TREASURE, EMPTY } RoomType;

typedef struct {
    char name[20];
    int health;
    int damage;
} Monster;

typedef struct {
    char name[20];
    int value;
} Treasure;

typedef struct {
    RoomType type;
    union {
        Monster monster;
        Treasure treasure;
    } entity;
} Room;

typedef struct {
    Room rooms[MAX_ROOMS];
    int currentRoom;
    int treasuresFound;
} Game;

void initGame(Game *game) {
    srand(time(NULL));
    game->currentRoom = 0;
    game->treasuresFound = 0;

    // Initialize rooms with random content
    for (int i = 0; i < MAX_ROOMS; i++) {
        int random = rand() % 3; // 0 = empty, 1 = monster, 2 = treasure
        game->rooms[i].type = (RoomType)random;
        
        if(random == MONSTER) {
            snprintf(game->rooms[i].entity.monster.name, sizeof(game->rooms[i].entity.monster.name), "Monster%d", i);
            game->rooms[i].entity.monster.health = rand() % 20 + 5;
            game->rooms[i].entity.monster.damage = rand() % 4 + 1;
        } else if(random == TREASURE) {
            snprintf(game->rooms[i].entity.treasure.name, sizeof(game->rooms[i].entity.treasure.name), "Treasure%d", i);
            game->rooms[i].entity.treasure.value = rand() % 100 + 10;
        }
    }
}

void printRoomDescription(const Room *room) {
    if (room->type == MONSTER) {
        printf("You enter a room and encounter a %s with %d health!\n", room->entity.monster.name, room->entity.monster.health);
    } else if (room->type == TREASURE) {
        printf("You discover a %s worth %d gold!\n", room->entity.treasure.name, room->entity.treasure.value);
    } else {
        printf("The room is empty.\n");
    }
}

int fightMonster(Monster *monster) {
    printf("You fight the %s!\n", monster->name);
    while (monster->health > 0) {
        printf("You attack! %s takes %d damage!\n", monster->name, monster->damage);
        monster->health -= monster->damage;
        if (monster->health <= 0) {
            printf("You have defeated the %s!\n", monster->name);
            return 1; // Monster defeated
        }
        printf("The %s attacks you back and deals %d damage!\n", monster->name, 2); // player gets hit for simplicity
    }
    return 0; // You lost
}

void collectTreasure(Game *game, int roomIndex) {
    int value = game->rooms[roomIndex].entity.treasure.value;
    game->treasuresFound += value;
    printf("You've collected a %s worth %d gold! Total treasure: %d\n", game->rooms[roomIndex].entity.treasure.name, value, game->treasuresFound);
}

void printStatus(const Game *game) {
    printf("You are in room %d, and you have found %d gold in treasures so far.\n", game->currentRoom, game->treasuresFound);
}

void moveToNextRoom(Game *game) {
    if (game->currentRoom < MAX_ROOMS - 1) {
        game->currentRoom++;
    } else {
        printf("You've reached the end of the dungeon!\n");
    }
}

void gameLoop(Game *game) {
    char command[20];
    while (1) {
        printStatus(game);
        printRoomDescription(&game->rooms[game->currentRoom]);

        if (game->rooms[game->currentRoom].type == MONSTER) {
            if (!fightMonster(&game->rooms[game->currentRoom].entity.monster)) {
                printf("Game Over! You were defeated!\n");
                break;
            }
        } else if (game->rooms[game->currentRoom].type == TREASURE) {
            collectTreasure(game, game->currentRoom);
        }

        printf("Enter 'next' to go to the next room or 'quit' to end the game: ");
        scanf("%s", command);

        if (strcmp(command, "next") == 0) {
            moveToNextRoom(game);
        } else if (strcmp(command, "quit") == 0) {
            printf("Thanks for playing! You found %d gold in treasure.\n", game->treasuresFound);
            break;
        } else {
            printf("Invalid command. Please enter 'next' or 'quit'.\n");
        }
    }
}

int main() {
    Game game;
    initGame(&game);
    gameLoop(&game);
    return 0;
}