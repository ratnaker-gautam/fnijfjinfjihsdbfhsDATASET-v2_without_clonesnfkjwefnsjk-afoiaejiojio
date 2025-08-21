//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define NUM_ROOMS 5
#define MAX_WIDTH 5
#define MAX_HEIGHT 5

typedef struct {
    int x, y;
    int width, height;
    char name[20];
} Room;

void generate_rooms(Room rooms[], int num_rooms) {
    for (int i = 0; i < num_rooms; i++) {
        rooms[i].width = rand() % MAX_WIDTH + 1;
        rooms[i].height = rand() % MAX_HEIGHT + 1;
        rooms[i].x = rand() % (WIDTH - rooms[i].width);
        rooms[i].y = rand() % (HEIGHT - rooms[i].height);
        snprintf(rooms[i].name, sizeof(rooms[i].name), "Room %d", i + 1);
    }
}

void print_dungeon(Room rooms[], int num_rooms) {
    char dungeon[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            dungeon[i][j] = '.';
        }
    }

    for (int i = 0; i < num_rooms; i++) {
        for (int y = rooms[i].y; y < rooms[i].y + rooms[i].height; y++) {
            for (int x = rooms[i].x; x < rooms[i].x + rooms[i].width; x++) {
                if (y < HEIGHT && x < WIDTH) {
                    dungeon[y][x] = '#';
                }
            }
        }
    }

    printf("Your Surreal Dungeon:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(dungeon[i][j]);
        }
        putchar('\n');
    }
    printf("\n");
}

void surreal_event() {
    const char* events[] = {
        "You encounter a reflecting pool that whispers your name.",
        "A painting of a cat comes to life and tries to dance with you.",
        "You find a floating door that leads nowhere.",
        "An illusionary maze appears on the walls, beckoning you to enter.",
        "The floor is made of candy, but it melts as you walk."
    };
    int random_index = rand() % (sizeof(events) / sizeof(events[0]));
    printf("%s\n", events[random_index]);
}

int main() {
    srand(time(NULL));
    Room rooms[NUM_ROOMS];
    generate_rooms(rooms, NUM_ROOMS);
    print_dungeon(rooms, NUM_ROOMS);
    surreal_event();
    return 0;
}