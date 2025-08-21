//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the game state
typedef struct {
    char *name;
    int health;
    int attack;
    int defense;
} character;

typedef struct {
    char *name;
    char *description;
    character *characters[10];
    int num_characters;
} room;

typedef struct {
    char *name;
    char *description;
    room *rooms[10];
    int num_rooms;
} world;

// Create a new character
character *new_character(char *name, int health, int attack, int defense) {
    character *c = malloc(sizeof(character));
    c->name = name;
    c->health = health;
    c->attack = attack;
    c->defense = defense;
    return c;
}

// Create a new room
room *new_room(char *name, char *description) {
    room *r = malloc(sizeof(room));
    r->name = name;
    r->description = description;
    r->num_characters = 0;
    return r;
}

// Create a new world
world *new_world(char *name, char *description) {
    world *w = malloc(sizeof(world));
    w->name = name;
    w->description = description;
    w->num_rooms = 0;
    return w;
}

// Add a character to a room
void add_character_to_room(room *r, character *c) {
    r->characters[r->num_characters++] = c;
}

// Add a room to a world
void add_room_to_world(world *w, room *r) {
    w->rooms[w->num_rooms++] = r;
}

// Print the game state
void print_game_state(world *w) {
    printf("World: %s\n", w->name);
    printf("Description: %s\n", w->description);
    for (int i = 0; i < w->num_rooms; i++) {
        room *r = w->rooms[i];
        printf("Room: %s\n", r->name);
        printf("Description: %s\n", r->description);
        for (int j = 0; j < r->num_characters; j++) {
            character *c = r->characters[j];
            printf("Character: %s\n", c->name);
            printf("Health: %d\n", c->health);
            printf("Attack: %d\n", c->attack);
            printf("Defense: %d\n", c->defense);
        }
    }
}

// Main game loop
int main() {
    // Create the world
    world *w = new_world("My World", "A world of adventure");

    // Create the rooms
    room *r1 = new_room("Room 1", "A small, dark room");
    room *r2 = new_room("Room 2", "A large, open room");
    room *r3 = new_room("Room 3", "A secret room");

    // Add the rooms to the world
    add_room_to_world(w, r1);
    add_room_to_world(w, r2);
    add_room_to_world(w, r3);

    // Create the characters
    character *c1 = new_character("Player", 100, 10, 10);
    character *c2 = new_character("Enemy", 100, 10, 10);

    // Add the characters to the rooms
    add_character_to_room(r1, c1);
    add_character_to_room(r2, c2);

    // Print the game state
    print_game_state(w);

    return 0;
}