//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_MONSTERS 5
#define EMPTY ' '
#define WALL '#'
#define PLAYER 'P'
#define MONSTER 'M'

typedef struct {
    int x, y;
} Position;

char dungeon[HEIGHT][WIDTH];
Position player;
Position monsters[MAX_MONSTERS];

void initialize_dungeon() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                dungeon[i][j] = WALL;
            } else {
                dungeon[i][j] = EMPTY;
            }
        }
    }
}

void place_player() {
    player.x = WIDTH / 2;
    player.y = HEIGHT / 2;
    dungeon[player.y][player.x] = PLAYER;
}

void place_monsters() {
    for (int i = 0; i < MAX_MONSTERS; i++) {
        do {
            monsters[i].x = rand() % (WIDTH - 2) + 1;
            monsters[i].y = rand() % (HEIGHT - 2) + 1;
        } while (dungeon[monsters[i].y][monsters[i].x] != EMPTY);
        dungeon[monsters[i].y][monsters[i].x] = MONSTER;
    }
}

void print_dungeon() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(dungeon[i][j]);
        }
        putchar('\n');
    }
}

void move_monsters() {
    for (int i = 0; i < MAX_MONSTERS; i++) {
        int direction = rand() % 4;
        int new_x = monsters[i].x;
        int new_y = monsters[i].y;

        switch (direction) {
            case 0: new_x--; break;  // Move left
            case 1: new_x++; break;  // Move right
            case 2: new_y--; break;  // Move up
            case 3: new_y++; break;  // Move down
        }

        if (dungeon[new_y][new_x] == EMPTY) {
            dungeon[monsters[i].y][monsters[i].x] = EMPTY;
            monsters[i].x = new_x;
            monsters[i].y = new_y;
            dungeon[new_y][new_x] = MONSTER;
        }
    }
}

void player_move(char direction) {
    int new_x = player.x;
    int new_y = player.y;

    switch (direction) {
        case 'w': new_y--; break; // Move up
        case 's': new_y++; break; // Move down
        case 'a': new_x--; break; // Move left
        case 'd': new_x++; break; // Move right
    }

    if (dungeon[new_y][new_x] == EMPTY) {
        dungeon[player.y][player.x] = EMPTY;
        player.x = new_x;
        player.y = new_y;
        dungeon[player.y][player.x] = PLAYER;
    }
}

int main() {
    srand(time(NULL));

    initialize_dungeon();
    place_player();
    place_monsters();

    while (1) {
        print_dungeon();
        char input = getchar();
        getchar(); // Consume the newline character after the input

        if (input == 'q') {
            break; // Exit game
        }

        player_move(input);
        move_monsters();
    }

    return 0;
}