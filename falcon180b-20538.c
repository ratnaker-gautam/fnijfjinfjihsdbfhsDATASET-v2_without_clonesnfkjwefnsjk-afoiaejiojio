//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define MAX_ROOMS 100

typedef struct {
    int x, y, width, height;
} Room;

Room rooms[MAX_ROOMS];
int num_rooms;

void generate_room(int x, int y, int width, int height) {
    Room r = { x, y, width, height };
    rooms[num_rooms++] = r;
}

void generate_map() {
    int i;
    num_rooms = 0;
    generate_room(0, 0, WIDTH, HEIGHT);

    for (i = 1; i < MAX_ROOMS; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        int width = rand() % (WIDTH / 2) + 1;
        int height = rand() % (HEIGHT / 2) + 1;
        generate_room(x, y, width, height);
    }
}

void print_map() {
    int i;
    for (i = 0; i < num_rooms; i++) {
        Room r = rooms[i];
        printf("+---+");
        for (int j = 0; j < r.width; j++) {
            printf("----+");
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    generate_map();
    print_map();
    return 0;
}