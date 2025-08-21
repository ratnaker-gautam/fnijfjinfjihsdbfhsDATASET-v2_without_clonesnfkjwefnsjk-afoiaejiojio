//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 10
#define NUM_ROOMS 5
#define ROOM_WIDTH 5
#define ROOM_HEIGHT 3

typedef struct {
    int x, y;
    char symbol;
} Entity;

typedef struct {
    int x, y, width, height;
} Room;

char dungeon[HEIGHT][WIDTH];
Entity player;

void init_dungeon() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            dungeon[i][j] = '.';
        }
    }
}

void carve_room(Room room) {
    for (int i = room.y; i < room.y + room.height; i++) {
        for (int j = room.x; j < room.x + room.width; j++) {
            if (i >= 0 && i < HEIGHT && j >= 0 && j < WIDTH) {
                dungeon[i][j] = '#';
            }
        }
    }
}

void generate_rooms() {
    for (int i = 0; i < NUM_ROOMS; i++) {
        Room room;
        room.width = ROOM_WIDTH;
        room.height = ROOM_HEIGHT;
        room.x = rand() % (WIDTH - ROOM_WIDTH - 1);
        room.y = rand() % (HEIGHT - ROOM_HEIGHT - 1);

        carve_room(room);
    }
}

void place_player() {
    player.x = 1;
    player.y = 1;
    dungeon[player.y][player.x] = 'P';
}

void print_dungeon() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(dungeon[i][j]);
        }
        putchar('\n');
    }
}

void surreal_event() {
    int event = rand() % 3;
    
    switch (event) {
        case 0:
            printf("You hear the walls whispering your name.\n");
            break;
        case 1:
            printf("A cloud of butterflies surrounds you, confusing your thoughts.\n");
            break;
        case 2:
            printf("The ground underneath you turns to liquid, but you stand firm.\n");
            break;
    }
}

void step() {
    surreal_event();
}

int main() {
    srand(time(NULL));
    init_dungeon();
    generate_rooms();
    place_player();
    
    while (1) {
        print_dungeon();
        step();

        char input;
        printf("Enter a command (w/a/s/d to move, q to quit): ");
        scanf(" %c", &input);

        if (input == 'q') {
            break;
        }

        dungeon[player.y][player.x] = '.';

        if (input == 'w' && player.y > 0) {
            player.y--;
        } else if (input == 's' && player.y < HEIGHT - 1) {
            player.y++;
        } else if (input == 'a' && player.x > 0) {
            player.x--;
        } else if (input == 'd' && player.x < WIDTH - 1) {
            player.x++;
        }

        dungeon[player.y][player.x] = 'P';
    }

    printf("Thank you for playing this surreal adventure!\n");
    return 0;
}