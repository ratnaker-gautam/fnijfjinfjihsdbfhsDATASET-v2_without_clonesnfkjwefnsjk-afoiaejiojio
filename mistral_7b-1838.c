//MISTRAL-7B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 11

typedef struct {
    int x, y;
} Position;

void generate_dungeon(int dungeon[WIDTH][HEIGHT]);
void print_dungeon(int dungeon[WIDTH][HEIGHT]);

int main() {
    srand(time(NULL));

    int dungeon[WIDTH][HEIGHT];
    generate_dungeon(dungeon);
    print_dungeon(dungeon);

    return 0;
}

void generate_dungeon(int dungeon[WIDTH][HEIGHT]) {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (i < 2 || i > HEIGHT - 3 || j < 2 || j > WIDTH - 3) {
                dungeon[j][i] = -1; // Wall
            } else {
                dungeon[j][i] = rand() % 2; // Floor or Stairs (0 for floor, 1 for stairs)
                if (dungeon[j][i] == 1 && (j < WIDTH - 2 || j > 0) && (i > 1 && i < HEIGHT - 2)) {
                    Position start;
                    start.x = j;
                    start.y = i;
                    dungeon[start.x][start.y] = 0; // Set player's starting position to floor
                }
            }
        }
    }
}

void print_dungeon(int dungeon[WIDTH][HEIGHT]) {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (dungeon[j][i] == -1) {
                printf("#");
            } else {
                printf("%c", dungeon[j][i] + 'A' - 1);
            }
        }
        printf("\n");
    }
}