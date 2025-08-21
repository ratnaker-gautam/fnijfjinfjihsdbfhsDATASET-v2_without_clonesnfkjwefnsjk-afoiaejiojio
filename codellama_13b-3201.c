//Code Llama-13B DATASET v1.0 Category: Haunted House Simulator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define NUM_PLAYERS 4
#define MAX_FLOOR 3
#define MAX_ROOMS 8
#define MAX_ITEMS 10

typedef struct {
    int x, y;
} Coord;

typedef struct {
    char name[20];
    bool visited;
    int items[MAX_ITEMS];
} Room;

typedef struct {
    Room rooms[MAX_ROOMS];
    int num_rooms;
    int current_room;
    int x, y;
} HauntedHouse;

void init_house(HauntedHouse* house) {
    srand(time(NULL));
    for (int i = 0; i < MAX_ROOMS; i++) {
        strcpy(house->rooms[i].name, "Room ");
        house->rooms[i].name[5] = '0' + i;
        house->rooms[i].visited = false;
        for (int j = 0; j < MAX_ITEMS; j++) {
            house->rooms[i].items[j] = 0;
        }
    }
    house->num_rooms = MAX_ROOMS;
    house->current_room = 0;
    house->x = 0;
    house->y = 0;
}

void move_player(HauntedHouse* house, int direction) {
    switch (direction) {
        case 0:
            house->x--;
            break;
        case 1:
            house->x++;
            break;
        case 2:
            house->y--;
            break;
        case 3:
            house->y++;
            break;
    }
}

void open_door(HauntedHouse* house) {
    int room_index = house->current_room;
    if (house->rooms[room_index].visited) {
        return;
    }
    house->rooms[room_index].visited = true;
    int door_index = rand() % house->rooms[room_index].items[0];
    if (door_index > 0) {
        int new_room_index = rand() % house->num_rooms;
        while (new_room_index == room_index) {
            new_room_index = rand() % house->num_rooms;
        }
        house->rooms[new_room_index].items[door_index]++;
        house->current_room = new_room_index;
    }
}

void collect_item(HauntedHouse* house) {
    int room_index = house->current_room;
    int item_index = rand() % house->rooms[room_index].items[1];
    if (item_index > 0) {
        house->rooms[room_index].items[1]--;
        house->rooms[room_index].items[0]++;
    }
}

void encounter_ghost(HauntedHouse* house) {
    int room_index = house->current_room;
    if (house->rooms[room_index].items[2] > 0) {
        house->rooms[room_index].items[2]--;
        if (house->rooms[room_index].items[2] == 0) {
            house->rooms[room_index].items[0]--;
        }
    } else {
        house->rooms[room_index].items[0]--;
    }
}

void game_over(HauntedHouse* house) {
    if (house->rooms[house->current_room].items[0] <= 0) {
        printf("Game Over!\n");
        exit(1);
    }
}

int main() {
    HauntedHouse house;
    init_house(&house);
    while (house.rooms[house.current_room].visited == false) {
        int direction = rand() % 4;
        move_player(&house, direction);
        open_door(&house);
        collect_item(&house);
        encounter_ghost(&house);
        game_over(&house);
    }
    printf("Congratulations! You have won the game!\n");
    return 0;
}