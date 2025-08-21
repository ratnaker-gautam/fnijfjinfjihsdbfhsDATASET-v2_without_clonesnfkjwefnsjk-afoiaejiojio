//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 10
#define MAX_MONSTERS 5

typedef struct {
    char name[30];
    int health;
    int attack;
} Monster;

typedef struct {
    char description[100];
    Monster monsters[MAX_MONSTERS];
    int monster_count;
} Room;

typedef struct {
    int health;
    int attack;
} Player;

void initialize_rooms(Room rooms[]) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        snprintf(rooms[i].description, sizeof(rooms[i].description), "You are in room %d. ", i + 1);
        rooms[i].monster_count = rand() % (MAX_MONSTERS + 1); // Random number of monsters
        for (int j = 0; j < rooms[i].monster_count; j++) {
            snprintf(rooms[i].monsters[j].name, sizeof(rooms[i].monsters[j].name), "Monster_%d_%d", i + 1, j + 1);
            rooms[i].monsters[j].health = rand() % 21 + 10; // Health between 10 and 30
            rooms[i].monsters[j].attack = rand() % 6 + 5; // Attack between 5 and 10
        }
    }
}

void display_room(const Room *room) {
    printf("%s\n", room->description);
    if (room->monster_count > 0) {
        printf("Monsters present:\n");
        for (int i = 0; i < room->monster_count; i++) {
            printf(" - %s (Health: %d, Attack: %d)\n", room->monsters[i].name, room->monsters[i].health, room->monsters[i].attack);
        }
    } else {
        printf("The room is empty.\n");
    }
}

int battle(Player *player, Monster *monster) {
    printf("You are fighting %s!\n", monster->name);
    while (player->health > 0 && monster->health > 0) {
        monster->health -= player->attack;
        printf("You attack %s! It has %d health left.\n", monster->name, monster->health);
        if (monster->health <= 0) {
            printf("You defeated %s!\n", monster->name);
            return 1; // Monster defeated
        }
        player->health -= monster->attack;
        printf("%s attacks you! You have %d health left.\n", monster->name, player->health);
    }
    return 0; // Player defeated
}

int main() {
    srand(time(NULL));
    
    Player player = {100, 10}; // Player starts with 100 health and 10 attack
    Room rooms[MAX_ROOMS];
    initialize_rooms(rooms);

    int current_room = 0;
    char command[10];

    printf("Welcome to the Dungeon Crawler Game!\n");
    printf("You have %d health and %d attack.\n", player.health, player.attack);

    while (1) {
        display_room(&rooms[current_room]);

        if (player.health <= 0) {
            printf("You have been defeated! Game over.\n");
            break;
        }

        printf("Enter a command (explore/fight/exit): ");
        scanf("%s", command);

        if (strcmp(command, "explore") == 0) {
            current_room = (current_room + 1) % MAX_ROOMS; // Move to the next room
            printf("You explore to the next room.\n");
        } else if (strcmp(command, "fight") == 0) {
            if (rooms[current_room].monster_count > 0) {
                for (int i = 0; i < rooms[current_room].monster_count; i++) {
                    if (battle(&player, &rooms[current_room].monsters[i]) == 0) {
                        printf("You have been defeated! Game over.\n");
                        return 0;
                    }
                }
                rooms[current_room].monster_count = 0; // Clear monsters after fighting
            } else {
                printf("There are no monsters to fight in this room.\n");
            }
        } else if (strcmp(command, "exit") == 0) {
            printf("Thanks for playing!\n");
            break;
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}