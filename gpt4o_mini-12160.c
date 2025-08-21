//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOM 6
#define MAX_MONSTERS 3
#define MAX_HEALTH 100
#define MIN_HEALTH 0

typedef enum { FALSE, TRUE } bool;

typedef struct {
    char name[20];
    int health;
    int damage;
} Monster;

typedef struct {
    char description[100];
    Monster monsters[MAX_MONSTERS];
    int monster_count;
} Room;

void init_rooms(Room rooms[]) {
    strcpy(rooms[0].description, "You are in a dusty old hall, cobwebs adorn the corners.");
    strcpy(rooms[1].description, "You've entered the sinister library, filled with ancient tomes.");
    strcpy(rooms[2].description, "This is the dimly lit kitchen, utensils clang eerily.");
    strcpy(rooms[3].description, "You've stumbled upon the ghostly dining room, where no one has eaten for decades.");
    strcpy(rooms[4].description, "Welcome to the eerie basement, uncomfortably cold and dark.");
    strcpy(rooms[5].description, "The attic looms above, filled with forgotten treasures and lurking shadows.");

    for (int i = 0; i < MAX_ROOM; i++) {
        rooms[i].monster_count = 0;
    }
}

void add_monster_to_room(Room *room, const char *name, int health, int damage) {
    if (room->monster_count < MAX_MONSTERS) {
        Monster new_monster;
        strncpy(new_monster.name, name, sizeof(new_monster.name));
        new_monster.health = health;
        new_monster.damage = damage;
        room->monsters[room->monster_count++] = new_monster;
    }
}

void encounter_monster(Monster *monster, int *player_health) {
    printf("A wild %s appears! It attacks you!\n", monster->name);
    while (monster->health > 0 && *player_health > MIN_HEALTH) {
        printf("Your health: %d, %s's health: %d\n", *player_health, monster->name, monster->health);
        printf("You attack the %s!\n", monster->name);
        monster->health -= rand() % 20 + 1;  // Player attack damage
        if (monster->health > 0) {
            *player_health -= monster->damage;  // Monster attacks back
            printf("The %s attacks back! Your health is now %d.\n", monster->name, *player_health);
        }
    }
    
    if (*player_health <= MIN_HEALTH) {
        printf("You have been defeated by the %s. Game Over!\n", monster->name);
        exit(0);
    } else {
        printf("You defeated the %s!\n", monster->name);
    }
}

void display_room(Room room, int player_health) {
    printf("\n%s\n", room.description);
    if (room.monster_count > 0) {
        for (int i = 0; i < room.monster_count; i++) {
            printf("There is a %s lurking here with health %d and damage %d!\n",
                   room.monsters[i].name, room.monsters[i].health, room.monsters[i].damage);
        }
    } else {
        printf("The room is empty, for now...\n");
    }
    printf("Your current health: %d\n", player_health);
}

int main() {
    srand(time(NULL));
    Room rooms[MAX_ROOM];
    int player_health = MAX_HEALTH;

    init_rooms(rooms);
    add_monster_to_room(&rooms[0], "Ghost", 30, 10);
    add_monster_to_room(&rooms[1], "Zombie", 40, 15);
    add_monster_to_room(&rooms[2], "Vampire", 50, 20);

    char command[10];
    int current_room = 0;

    printf("Welcome to the Haunted House Simulator!\n");
    printf("You will navigate through rooms filled with monsters.\n");
    printf("Type 'look' to look around, 'next' to go to the next room, and 'quit' to exit.\n");

    while (player_health > MIN_HEALTH) {
        display_room(rooms[current_room], player_health);
        
        if (rooms[current_room].monster_count > 0) {
            for (int i = 0; i < rooms[current_room].monster_count; i++) {
                encounter_monster(&rooms[current_room].monsters[i], &player_health);
            }
            rooms[current_room].monster_count = 0;  // Monsters are defeated
        }
        
        printf("What do you want to do? ");
        scanf("%s", command);

        if (strcmp(command, "next") == 0) {
            current_room = (current_room + 1) % MAX_ROOM;
        } else if (strcmp(command, "look") == 0) {
            display_room(rooms[current_room], player_health);
        } else if (strcmp(command, "quit") == 0) {
            printf("Exiting the game. Farewell...\n");
            break;
        } else {
            printf("Unknown command. Try 'look', 'next' or 'quit'.\n");
        }
    }

    return 0;
}