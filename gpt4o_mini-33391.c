//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 5
#define MAX_MONSTERS 3
#define MAX_TREASURES 3

typedef struct {
    char name[30];
    int health;
} Monster;

typedef struct {
    char name[30];
    int value;
} Treasure;

typedef struct {
    char description[100];
    Monster monsters[MAX_MONSTERS];
    Treasure treasures[MAX_TREASURES];
    int monster_count;
    int treasure_count;
} Room;

Room rooms[MAX_ROOMS];

// Function to initialize rooms
void initialize_rooms() {
    strcpy(rooms[0].description, "You enter a damp, dark room with flickering shadows.");
    strcpy(rooms[1].description, "This chamber feels cold and you can hear strange noises.");
    strcpy(rooms[2].description, "You find a room filled with glittering treasures.");
    strcpy(rooms[3].description, "A small room with a giant spider lurking in the corner.");
    strcpy(rooms[4].description, "A mysterious room that sends chills down your spine.");

    for(int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].monster_count = rand() % 2; // 0 or 1 monster
        rooms[i].treasure_count = rand() % 2; // 0 or 1 treasure

        if(rooms[i].monster_count > 0) {
            strcpy(rooms[i].monsters[0].name, "Goblin");
            rooms[i].monsters[0].health = 30;
        }
        if(rooms[i].treasure_count > 0) {
            strcpy(rooms[i].treasures[0].name, "Gold Coin");
            rooms[i].treasures[0].value = 100;
        }
    }
}

// Function to display room information
void display_room(int room_index) {
    printf("%s\n", rooms[room_index].description);
    if(rooms[room_index].monster_count > 0) {
        printf("A wild %s appears!\n", rooms[room_index].monsters[0].name);
    }
    if(rooms[room_index].treasure_count > 0) {
        printf("You see a treasure: %s (Value: %d)\n", rooms[room_index].treasures[0].name, rooms[room_index].treasures[0].value);
    }
}

// Function to simulate a battle with a monster
void battle(Monster* monster) {
    printf("You engage in battle with the %s!\n", monster->name);
    int player_health = 100;
    int player_attack = 15;
    while(player_health > 0 && monster->health > 0) {
        monster->health -= player_attack;
        printf("You attack the %s! Monster's health: %d\n", monster->name, monster->health);
        if(monster->health > 0) {
            player_health -= 10; // Monster attacks back
            printf("The %s attacks you! Your health: %d\n", monster->name, player_health);
        }
    }
    if(player_health > 0) {
        printf("You defeated the %s!\n", monster->name);
    } else {
        printf("You have been defeated by the %s...\n", monster->name);
        exit(0);
    }
}

// Function to collect treasure
void collect_treasure(Treasure* treasure) {
    printf("You collected: %s (Value: %d)\n", treasure->name, treasure->value);
}

int main() {
    srand(time(NULL));
    initialize_rooms();

    int current_room = 0;
    char command[20];

    printf("Welcome to Brave Quest!\n");

    while(1) {
        display_room(current_room);

        printf("Enter command (explore, fight, collect, exit): ");
        scanf("%s", command);

        if(strcmp(command, "explore") == 0) {
            current_room = (current_room + 1) % MAX_ROOMS; // Move to the next room
        } else if(strcmp(command, "fight") == 0 && rooms[current_room].monster_count > 0) {
            battle(&rooms[current_room].monsters[0]);
        } else if(strcmp(command, "collect") == 0 && rooms[current_room].treasure_count > 0) {
            collect_treasure(&rooms[current_room].treasures[0]);
            rooms[current_room].treasure_count = 0; // Treasure collected
        } else if(strcmp(command, "exit") == 0) {
            printf("Thank you for playing Brave Quest!\n");
            break;
        } else {
            printf("Invalid command or no action available in this room.\n");
        }
    }

    return 0;
}