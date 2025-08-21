//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 10
#define MAX_EXITS 4

typedef struct Room {
    int exits[MAX_EXITS];
    int num_exits;
    char description[80];
} Room;

Room rooms[MAX_ROOMS];
int num_rooms;

void init_rooms() {
    num_rooms = 0;

    Room room1 = { {2, 3}, 2, "You are in a dark hallway." };
    rooms[num_rooms++] = room1;

    Room room2 = { {1, 3, 4}, 3, "You are in a small, dimly lit room." };
    rooms[num_rooms++] = room2;

    Room room3 = { {1, 2, 4}, 3, "You are in a large, open room." };
    rooms[num_rooms++] = room3;

    Room room4 = { {2, 3}, 2, "You are in a narrow, winding corridor." };
    rooms[num_rooms++] = room4;
}

void print_room(int room_index) {
    Room room = rooms[room_index];

    printf("%s\n", room.description);

    if (room.num_exits == 0) {
        printf("You are trapped!\n");
    } else {
        printf("Exits:");
        for (int i = 0; i < room.num_exits; i++) {
            printf(" %d", room.exits[i]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    init_rooms();

    int current_room = 0;

    while (1) {
        print_room(current_room);

        if (rooms[current_room].num_exits == 0) {
            break;
        }

        int next_room = rooms[current_room].exits[rand() % rooms[current_room].num_exits];

        current_room = next_room;
    }

    printf("You have escaped the haunted house!\n");

    return 0;
}