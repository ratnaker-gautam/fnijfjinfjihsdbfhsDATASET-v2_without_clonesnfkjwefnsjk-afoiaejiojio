//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 100
#define MAX_ROOM_SIZE 10

enum {
    WALL = '#',
    FLOOR = '.',
    DOOR = '+',
    PLAYER = '@'
};

struct room {
    int x, y;
    int width, height;
};

void generate_room(struct room *room) {
    room->x = rand() % MAX_ROOM_SIZE;
    room->y = rand() % MAX_ROOM_SIZE;
    room->width = rand() % MAX_ROOM_SIZE + 1;
    room->height = rand() % MAX_ROOM_SIZE + 1;
}

void generate_rooms(struct room rooms[MAX_ROOMS]) {
    int num_rooms = rand() % MAX_ROOMS + 1;
    for (int i = 0; i < num_rooms; i++) {
        generate_room(&rooms[i]);
    }
}

void generate_maze(char maze[MAX_ROOM_SIZE][MAX_ROOM_SIZE], struct room rooms[MAX_ROOMS]) {
    for (int i = 0; i < MAX_ROOM_SIZE; i++) {
        for (int j = 0; j < MAX_ROOM_SIZE; j++) {
            maze[i][j] = WALL;
        }
    }

    for (int i = 0; i < MAX_ROOMS; i++) {
        for (int j = rooms[i].x; j < rooms[i].x + rooms[i].width; j++) {
            for (int k = rooms[i].y; k < rooms[i].y + rooms[i].height; k++) {
                maze[j][k] = FLOOR;
            }
        }
    }
}

void print_maze(char maze[MAX_ROOM_SIZE][MAX_ROOM_SIZE]) {
    for (int i = 0; i < MAX_ROOM_SIZE; i++) {
        for (int j = 0; j < MAX_ROOM_SIZE; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    char maze[MAX_ROOM_SIZE][MAX_ROOM_SIZE];
    struct room rooms[MAX_ROOMS];

    generate_rooms(rooms);
    generate_maze(maze, rooms);

    int player_x = rand() % MAX_ROOM_SIZE;
    int player_y = rand() % MAX_ROOM_SIZE;

    while (1) {
        system("clear");
        print_maze(maze);

        printf("Player: @\n");
        maze[player_x][player_y] = PLAYER;

        getchar();
    }

    return 0;
}