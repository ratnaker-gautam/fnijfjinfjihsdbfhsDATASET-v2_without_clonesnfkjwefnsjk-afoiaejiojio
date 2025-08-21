//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH  80
#define HEIGHT 24

struct room {
    int x, y, width, height;
};
struct room rooms[10];
int num_rooms = 0;

void generate_rooms() {
    int i, j;

    for (i = 0; i < 10; i++) {
        rooms[i].x = rand() % (WIDTH - 2) + 1;
        rooms[i].y = rand() % (HEIGHT - 2) + 1;
        rooms[i].width = rand() % (WIDTH - 4) + 4;
        rooms[i].height = rand() % (HEIGHT - 4) + 4;
    }

    for (i = 0; i < 10; i++) {
        for (j = i + 1; j < 10; j++) {
            if (rooms[i].x + rooms[i].width > rooms[j].x &&
                rooms[i].x < rooms[j].x + rooms[j].width &&
                rooms[i].y + rooms[i].height > rooms[j].y &&
                rooms[i].y < rooms[j].y + rooms[j].height) {
                generate_rooms();
                return;
            }
        }
    }
}

void print_rooms() {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int in_room = 0;
            for (int k = 0; k < num_rooms; k++) {
                if (j >= rooms[k].x && j < rooms[k].x + rooms[k].width &&
                    i >= rooms[k].y && i < rooms[k].y + rooms[k].height) {
                    in_room = 1;
                    break;
                }
            }
            if (in_room) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    generate_rooms();
    print_rooms();
    return 0;
}