//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define MAX_ROOMS 10
#define MAX_MONSTERS 5
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    int scare_level;
} Monster;

typedef struct {
    char description[256];
    Monster monsters[MAX_MONSTERS];
    int monster_count;
    int visited;
} Room;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int health;
    int treasures_collected;
} Player;

void initialize_rooms(Room *rooms) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        snprintf(rooms[i].description, sizeof(rooms[i].description), "You are in room %d. It's dark and eerie.", i + 1);
        rooms[i].monster_count = rand() % (MAX_MONSTERS + 1);
        rooms[i].visited = 0;

        for (int j = 0; j < rooms[i].monster_count; j++) {
            snprintf(rooms[i].monsters[j].name, sizeof(rooms[i].monsters[j].name), "Monster_%d_%d", i + 1, j + 1);
            rooms[i].monsters[j].scare_level = rand() % 100;
        }
    }
}

void display_room(Room *room) {
    printf("%s\n", room->description);
    if (room->monster_count > 0) {
        printf("Monsters present:\n");
        for (int j = 0; j < room->monster_count; j++) {
            printf(" - %s (Scare Level: %d)\n", room->monsters[j].name, room->monsters[j].scare_level);
        }
    } else {
        printf("No monsters in this room.\n");
    }
}

int encounter_monster(Player *player, Monster *monster) {
    printf("Encountered %s! Scare Level: %d\n", monster->name, monster->scare_level);
    
    if (player->health > monster->scare_level) {
        printf("You bravely faced the monster and escaped!\n");
        return 1; // Escape successful
    } else {
        printf("The monster scared you! You lost health.\n");
        player->health -= (monster->scare_level / 2);
        return 0; // Escape failed
    }
}

void start_game(Player *player, Room *rooms) {
    int current_room = 0;
    char command[10];
    
    printf("Welcome to the Haunted House Simulator!\n");
    printf("Your name: ");
    scanf("%s", player->name);
    player->health = 100;
    player->treasures_collected = 0;

    while (player->health > 0 && current_room < MAX_ROOMS) {
        rooms[current_room].visited = 1;
        display_room(&rooms[current_room]);

        printf("What would you like to do? (explore, move, exit): ");
        scanf("%s", command);

        if (strcmp(command, "explore") == 0) {
            if (rooms[current_room].monster_count > 0) {
                for (int j = 0; j < rooms[current_room].monster_count; j++) {
                    encounter_monster(player, &rooms[current_room].monsters[j]);
                }
            }
            rooms[current_room].monster_count = 0; // Monsters gone after encounter
        } else if (strcmp(command, "move") == 0) {
            current_room++;
            if (current_room >= MAX_ROOMS) {
                printf("You've reached the end of the haunted house!\n");
                break;
            }
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the game. Farewell!\n");
            return;
        } else {
            printf("Invalid command! Try again.\n");
        }

        if (player->health <= 0) {
            printf("You have been scared to death! Game over.\n");
            return;
        }

        usleep(1000000); // Sleep for a second for dramatic effect
    }

    if (player->health > 0) {
        printf("Congratulations, %s! You survived the haunted house!\n", player->name);
    }
}

int main() {
    srand(time(NULL));

    Player player;
    Room rooms[MAX_ROOMS];

    initialize_rooms(rooms);
    start_game(&player, rooms);

    return 0;
}