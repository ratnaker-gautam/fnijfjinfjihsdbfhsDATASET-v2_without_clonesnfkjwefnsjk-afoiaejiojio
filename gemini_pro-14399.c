//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the player's stats
struct player {
    char name[20];
    int health;
    int attack;
    int defense;
};

// Define the game world
struct world {
    char *name;
    char *description;
    struct room *rooms;
};

// Define a room
struct room {
    char *name;
    char *description;
    struct item *items;
    struct monster *monsters;
};

// Define an item
struct item {
    char *name;
    char *description;
    int value;
};

// Define a monster
struct monster {
    char *name;
    char *description;
    int health;
    int attack;
    int defense;
};

// Create the player
struct player player;

// Create the world
struct world world;

// Create the rooms
struct room room1;
struct room room2;
struct room room3;

// Create the items
struct item item1;
struct item item2;
struct item item3;

// Create the monsters
struct monster monster1;
struct monster monster2;
struct monster monster3;

// Initialize the player
void init_player() {
    strcpy(player.name, "Player");
    player.health = 100;
    player.attack = 10;
    player.defense = 10;
}

// Initialize the world
void init_world() {
    world.name = "World";
    world.description = "A medieval world filled with danger and adventure.";
    world.rooms = &room1;
}

// Initialize the rooms
void init_rooms() {
    room1.name = "Room 1";
    room1.description = "A small, dark room with a single door.";
    room1.items = &item1;
    room1.monsters = &monster1;

    room2.name = "Room 2";
    room2.description = "A larger room with a window and a fireplace.";
    room2.items = &item2;
    room2.monsters = &monster2;

    room3.name = "Room 3";
    room3.description = "A secret room with a hidden treasure chest.";
    room3.items = &item3;
    room3.monsters = &monster3;
}

// Initialize the items
void init_items() {
    item1.name = "Sword";
    item1.description = "A sharp sword that can be used to attack monsters.";
    item1.value = 100;

    item2.name = "Shield";
    item2.description = "A sturdy shield that can be used to defend against monsters.";
    item2.value = 100;

    item3.name = "Treasure Chest";
    item3.description = "A wooden chest filled with gold and jewels.";
    item3.value = 1000;
}

// Initialize the monsters
void init_monsters() {
    monster1.name = "Goblin";
    monster1.description = "A small, green creature with sharp teeth.";
    monster1.health = 100;
    monster1.attack = 10;
    monster1.defense = 10;

    monster2.name = "Orc";
    monster2.description = "A large, powerful creature with a battle axe.";
    monster2.health = 200;
    monster2.attack = 20;
    monster2.defense = 20;

    monster3.name = "Dragon";
    monster3.description = "A huge, fire-breathing creature with scales of steel.";
    monster3.health = 1000;
    monster3.attack = 100;
    monster3.defense = 100;
}

// Print the player's stats
void print_player_stats() {
    printf("Name: %s\n", player.name);
    printf("Health: %d\n", player.health);
    printf("Attack: %d\n", player.attack);
    printf("Defense: %d\n", player.defense);
}

// Print the world description
void print_world_description() {
    printf("%s\n", world.description);
}

// Print the room description
void print_room_description() {
    printf("%s\n", room1.description);
}

// Print the item description
void print_item_description() {
    printf("%s\n", item1.description);
}

// Print the monster description
void print_monster_description() {
    printf("%s\n", monster1.description);
}

// Handle the player's input
void handle_input() {
    char input[20];
    printf("> ");
    scanf("%s", input);

    if (strcmp(input, "look") == 0) {
        print_room_description();
    } else if (strcmp(input, "attack") == 0) {
        attack_monster();
    } else if (strcmp(input, "take") == 0) {
        take_item();
    } else if (strcmp(input, "exit") == 0) {
        exit(0);
    } else {
        printf("Invalid input.\n");
    }
}

// Attack the monster
void attack_monster() {
    int damage = player.attack - monster1.defense;
    if (damage > 0) {
        monster1.health -= damage;
        printf("You hit the monster for %d damage.\n", damage);
    } else {
        printf("Your attack missed.\n");
    }

    if (monster1.health <= 0) {
        printf("You killed the monster.\n");
        // TODO: Add code to give the player experience points.
    } else {
        int damage = monster1.attack - player.defense;
        if (damage > 0) {
            player.health -= damage;
            printf("The monster hit you for %d damage.\n", damage);
        } else {
            printf("The monster's attack missed.\n");
        }

        if (player.health <= 0) {
            printf("You died.\n");
            // TODO: Add code to end the game.
        }
    }
}

// Take the item
void take_item() {
    // TODO: Add code to check if the item is in the room.
    // TODO: Add code to add the item to the player's inventory.
    printf("You took the item.\n");
}

// Main game loop
int main() {
    // Initialize the game
    init_player();
    init_world();
    init_rooms();
    init_items();
    init_monsters();

    // Print the welcome message
    printf("Welcome to the medieval world of adventure.\n");

    // Game loop
    while (1) {
        // Print the player's stats
        print_player_stats();

        // Print the world description
        print_world_description();

        // Print the room description
        print_room_description();

        // Handle the player's input
        handle_input();
    }

    return 0;
}