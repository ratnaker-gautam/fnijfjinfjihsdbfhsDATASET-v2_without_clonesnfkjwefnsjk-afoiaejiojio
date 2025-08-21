//MISTRAL-7B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 25
#define HEIGHT 15
#define DEPTH 5

typedef struct {
    int x, y;
} Position;

char dungeon[WIDTH][HEIGHT];
Position player = {WIDTH / 2, HEIGHT - 1};

void generate_room(int x, int y, int width, int height) {
    int i, j;

    for (i = y; i < y + height; i++) {
        for (j = x; j < x + width; j++) {
            dungeon[j][i] = '.' == rand() % 2 ? '.' : '#';
        }
    }

    for (i = y; i < y + height; i++) {
        dungeon[x][i] = ' ';
        dungeon[x + width - 1][i] = ' ';
    }

    for (i = x + 1; i < x + width - 1; i++) {
        dungeon[i][y] = ' ';
        dungeon[i][y + height - 1] = ' ';
    }

    dungeon[x + width / 2][y + height / 2] = '@';
}

void generate_dungeon() {
    int i, j, room_x, room_y, room_width, room_height;

    srand(time(NULL));

    for (i = 0; i < DEPTH; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (i == 0 || i == DEPTH - 1 || j == 0 || j == WIDTH - 1) {
                dungeon[j][i] = '#';
            } else {
                do {
                    room_x = rand() % (WIDTH - 4) + 1;
                    room_y = rand() % (HEIGHT - 4) + 1;
                    room_width = 2 + rand() % (WIDTH / 2);
                    room_height = 2 + rand() % (HEIGHT / 2);
                } while (room_x + room_width > WIDTH || room_y + room_height > HEIGHT);

                generate_room(room_x, room_y, room_width, room_height);
            }
        }
    }
}

void print_dungeon() {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", dungeon[j][i]);
        }
        printf("\n");
    }
}

int main() {
    generate_dungeon();
    print_dungeon();

    while (1) {
        printf("\nPlayer position: (%d, %d)\n", player.x, player.y);
        // Add game logic here
    }

    return 0;
}