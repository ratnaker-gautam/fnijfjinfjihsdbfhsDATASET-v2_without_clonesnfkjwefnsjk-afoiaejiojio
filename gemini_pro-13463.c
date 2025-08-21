//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 10

struct room {
    int north;
    int east;
    int south;
    int west;
    int visited;
};

struct room rooms[MAX_ROOMS];
int current_room;

void init_rooms() {
    int i;

    for (i = 0; i < MAX_ROOMS; i++) {
        rooms[i].north = -1;
        rooms[i].east = -1;
        rooms[i].south = -1;
        rooms[i].west = -1;
        rooms[i].visited = 0;
    }
}

void generate_dungeon() {
    int i, j, k;
    int num_rooms;
    int stack[MAX_ROOMS];
    int top = 0;

    num_rooms = rand() % MAX_ROOMS + 1;

    current_room = rand() % num_rooms;

    for (i = 0; i < num_rooms; i++) {
        if (i == current_room) {
            rooms[i].visited = 1;
            stack[top++] = i;
        }

        while (top > 0) {
            int room = stack[--top];

            for (j = 0; j < 4; j++) {
                int direction = rand() % 4;
                int next_room = -1;

                switch (direction) {
                    case 0:
                        next_room = rooms[room].north;
                        break;
                    case 1:
                        next_room = rooms[room].east;
                        break;
                    case 2:
                        next_room = rooms[room].south;
                        break;
                    case 3:
                        next_room = rooms[room].west;
                        break;
                }

                if (next_room == -1) {
                    switch (direction) {
                        case 0:
                            rooms[room].north = i;
                            break;
                        case 1:
                            rooms[room].east = i;
                            break;
                        case 2:
                            rooms[room].south = i;
                            break;
                        case 3:
                            rooms[room].west = i;
                            break;
                    }

                    stack[top++] = i;
                    stack[top++] = next_room;
                } else if (!rooms[next_room].visited) {
                    stack[top++] = room;
                    stack[top++] = next_room;
                }
            }
        }
    }
}

void print_dungeon() {
    int i, j;

    for (i = 0; i < MAX_ROOMS; i++) {
        printf("Room %d:\n", i);

        for (j = 0; j < 4; j++) {
            switch (j) {
                case 0:
                    printf("    North: %d\n", rooms[i].north);
                    break;
                case 1:
                    printf("    East: %d\n", rooms[i].east);
                    break;
                case 2:
                    printf("    South: %d\n", rooms[i].south);
                    break;
                case 3:
                    printf("    West: %d\n", rooms[i].west);
                    break;
            }
        }

        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    init_rooms();
    generate_dungeon();
    print_dungeon();

    return 0;
}