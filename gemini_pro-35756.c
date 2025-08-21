//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 10
#define MAX_EXITS 4

typedef struct room {
    int num_exits;
    int exits[MAX_EXITS];
    char description[80];
} room;

room rooms[MAX_ROOMS];
int num_rooms = 0;

void generate_rooms() {
    int i, j;

    for (i = 0; i < MAX_ROOMS; i++) {
        rooms[i].num_exits = rand() % MAX_EXITS;
        for (j = 0; j < rooms[i].num_exits; j++) {
            rooms[i].exits[j] = rand() % MAX_ROOMS;
        }
        sprintf(rooms[i].description, "Room %d", i);
    }

    num_rooms = MAX_ROOMS;
}

void print_room(int room_num) {
    int i;

    printf("You are in %s.\n", rooms[room_num].description);

    if (rooms[room_num].num_exits == 0) {
        printf("There are no exits from this room.\n");
    } else {
        printf("Exits:");
        for (i = 0; i < rooms[room_num].num_exits; i++) {
            printf(" %d", rooms[room_num].exits[i]);
        }
        printf("\n");
    }
}

int main() {
    int current_room;
    int next_room;
    char input[2];

    srand(time(NULL));

    generate_rooms();

    current_room = 0;

    while (1) {
        print_room(current_room);

        printf("Enter a room number to move to, or q to quit: ");
        fgets(input, 2, stdin);

        if (input[0] == 'q') {
            break;
        }

        next_room = atoi(input);

        if (next_room < 0 || next_room >= num_rooms) {
            printf("Invalid room number.\n");
        } else {
            current_room = next_room;
        }
    }

    return 0;
}