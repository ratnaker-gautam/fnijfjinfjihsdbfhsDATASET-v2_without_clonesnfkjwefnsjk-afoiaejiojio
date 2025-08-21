//Gemma-7B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

#define MAX_ROOM_COUNT 10

typedef struct Room {
    char **walls;
    struct Room* next;
} Room;

Room* generate_room(int room_count) {
    Room* rooms = NULL;
    for (int i = 0; i < room_count; i++) {
        rooms = malloc(sizeof(Room));
        rooms->walls = malloc(4 * sizeof(char*));
        for (int j = 0; j < 4; j++) {
            rooms->walls[j] = malloc(20 * sizeof(char));
        }
        rooms->next = NULL;
        rooms->walls[0][0] = 'A';
        rooms->walls[1][0] = 'B';
        rooms->walls[2][0] = 'C';
        rooms->walls[3][0] = 'D';
        generate_walls(rooms);
    }
    return rooms;
}

void generate_walls(Room* room) {
    // Randomly choose 2 walls to be solid
    int walls_to_block = rand() % 2;
    switch (walls_to_block) {
        case 0:
            room->walls[0][0] = '#';
            room->walls[1][0] = '#';
            break;
        case 1:
            room->walls[2][0] = '#';
            room->walls[3][0] = '#';
            break;
        default:
            room->walls[0][0] = '#';
            room->walls[2][0] = '#';
            break;
    }
}

int main() {
    Room* rooms = generate_room(MAX_ROOM_COUNT);
    // Print room layout
    for (Room* r = rooms; r; r = r->next) {
        for (int i = 0; i < 20; i++) {
            for (int j = 0; j < 4; j++) {
                printf("%c ", r->walls[j][i]);
            }
            printf("\n");
        }
    }

    return 0;
}