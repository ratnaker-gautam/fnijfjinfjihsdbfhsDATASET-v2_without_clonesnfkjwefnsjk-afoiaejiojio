//MISTRAL-7B DATASET v1.0 Category: Haunted House Simulator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROOMS 10
#define MIN_GHOSTS 1
#define MAX_GHOSTS 5
#define MIN_LIGHT 50
#define MAX_LIGHT 100

typedef struct {
    int number;
    int light_level;
    int num_ghosts;
} Room;

void simulate_haunted_house(Room *rooms) {
    srand(time(NULL));

    for (int i = 0; i < NUM_ROOMS; ++i) {
        rooms[i].number = i + 1;
        rooms[i].light_level = rand() % (MAX_LIGHT - MIN_LIGHT + 1) + MIN_LIGHT;
        rooms[i].num_ghosts = rand() % (MAX_GHOSTS - MIN_GHOSTS + 1) + MIN_GHOSTS;

        printf("Room %d:\n", rooms[i].number);
        printf("Light level: %d\n", rooms[i].light_level);
        printf("Number of ghosts: %d\n", rooms[i].num_ghosts);

        if (rooms[i].num_ghosts > 0) {
            printf("Ghosts present!\n");
            for (int j = 0; j < rooms[i].num_ghosts; ++j) {
                int ghost_number = rand() % NUM_ROOMS + 1;
                while (ghost_number == rooms[i].number) {
                    ghost_number = rand() % NUM_ROOMS + 1;
                }
                printf("Ghost %d is wandering in Room %d.\n", j + 1, ghost_number);
            }
        } else {
            printf("No ghosts present.\n");
        }
        printf("\n");
    }
}

int main() {
    Room rooms[NUM_ROOMS];

    simulate_haunted_house(rooms);

    return 0;
}