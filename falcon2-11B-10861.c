//Falcon2-11B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOM 100
#define MAX_ITEM 100
#define MAX_PLAYER 100

typedef struct room_info {
    int x, y;
    char name[50];
    int num_items;
    int num_players;
} room_info;

typedef struct item_info {
    int x, y;
    char name[50];
    int value;
} item_info;

typedef struct player_info {
    int x, y;
    char name[50];
    int health;
} player_info;

void generate_map(room_info rooms[MAX_ROOM], item_info items[MAX_ITEM], player_info players[MAX_PLAYER]) {
    // TODO: Generate a map of rooms, items, and players
    
    // Randomly place rooms and items in the map
    for (int i = 0; i < MAX_ROOM; i++) {
        rooms[i].x = rand() % 100;
        rooms[i].y = rand() % 100;
        sprintf(rooms[i].name, "Room %d", i);
    }
    
    for (int i = 0; i < MAX_ITEM; i++) {
        items[i].x = rand() % 100;
        items[i].y = rand() % 100;
        sprintf(items[i].name, "Item %d", i);
        items[i].value = rand() % 100;
    }
    
    for (int i = 0; i < MAX_PLAYER; i++) {
        players[i].x = rand() % 100;
        players[i].y = rand() % 100;
        sprintf(players[i].name, "Player %d", i);
        players[i].health = rand() % 100;
    }
}

void print_map(room_info rooms[MAX_ROOM], item_info items[MAX_ITEM], player_info players[MAX_PLAYER]) {
    // TODO: Print the map of rooms, items, and players
    
    for (int i = 0; i < MAX_ROOM; i++) {
        printf("Room %d (%d, %d): %s\n", i, rooms[i].x, rooms[i].y, rooms[i].name);
    }
    
    for (int i = 0; i < MAX_ITEM; i++) {
        printf("Item %d (%d, %d): %s (value: %d)\n", i, items[i].x, items[i].y, items[i].name, items[i].value);
    }
    
    for (int i = 0; i < MAX_PLAYER; i++) {
        printf("Player %d (%d, %d): %s (health: %d)\n", i, players[i].x, players[i].y, players[i].name, players[i].health);
    }
}

int main() {
    room_info rooms[MAX_ROOM];
    item_info items[MAX_ITEM];
    player_info players[MAX_PLAYER];
    
    srand(time(NULL)); // Seed the random number generator
    
    generate_map(rooms, items, players);
    print_map(rooms, items, players);
    
    return 0;
}