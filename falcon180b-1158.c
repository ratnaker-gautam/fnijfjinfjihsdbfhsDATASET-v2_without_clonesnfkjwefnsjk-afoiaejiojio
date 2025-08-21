//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define MAX_ROOMS 100
#define MAX_ROOM_SIZE 10

// Struct for rooms
typedef struct {
    int x, y;
    char type;
} Room;

// Struct for player
typedef struct {
    int x, y;
    char symbol;
} Player;

// Function to display the map
void display_map(Room rooms[], int num_rooms) {
    for (int i = 0; i < num_rooms; i++) {
        printf("%c ", rooms[i].type);
    }
    printf("\n");
}

// Function to generate a random number between min and max
int rand_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to generate a random room
Room generate_room() {
    Room room;
    room.x = rand_range(0, MAX_ROOM_SIZE - 1);
    room.y = rand_range(0, MAX_ROOM_SIZE - 1);
    room.type = rand() % 4; // 0 = empty, 1 = wall, 2 = treasure, 3 = enemy
    return room;
}

// Function to generate a map of rooms
void generate_map(Room rooms[], int num_rooms) {
    for (int i = 0; i < num_rooms; i++) {
        rooms[i] = generate_room();
    }
}

// Function to move the player
void move_player(Player *player, Room rooms[], int num_rooms, int dx, int dy) {
    int new_x = player->x + dx;
    int new_y = player->y + dy;

    if (new_x >= 0 && new_x < MAX_ROOM_SIZE && new_y >= 0 && new_y < MAX_ROOM_SIZE &&
        rooms[new_x + new_y * MAX_ROOM_SIZE].type!= 1) { // 1 = wall
        player->x = new_x;
        player->y = new_y;
    }
}

// Function to check for treasure or enemy in the player's room
void check_room(Player *player, Room rooms[], int num_rooms) {
    int room_x = player->x;
    int room_y = player->y;

    if (rooms[room_x + room_y * MAX_ROOM_SIZE].type == 2) { // 2 = treasure
        printf("You found treasure!\n");
    } else if (rooms[room_x + room_y * MAX_ROOM_SIZE].type == 3) { // 3 = enemy
        printf("You encountered an enemy!\n");
    }
}

int main() {
    srand(time(NULL));

    Room rooms[MAX_ROOMS];
    generate_map(rooms, MAX_ROOMS);

    Player player;
    player.x = 0;
    player.y = 0;
    player.symbol = '@';

    while (1) {
        display_map(rooms, MAX_ROOMS);

        move_player(&player, rooms, MAX_ROOMS, 0, 1);
        check_room(&player, rooms, MAX_ROOMS);

        if (player.x == MAX_ROOM_SIZE - 1 && player.y == MAX_ROOM_SIZE - 1) {
            printf("You won!\n");
            break;
        }

        getchar(); // Pause
    }

    return 0;
}