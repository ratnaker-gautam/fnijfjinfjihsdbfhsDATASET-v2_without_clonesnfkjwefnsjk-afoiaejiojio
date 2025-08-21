//MISTRAL-7B DATASET v1.0 Category: Haunted House Simulator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROOMS 10
#define NUM_GHOSTS 5
#define MIN_X 0
#define MAX_X NUM_ROOMS - 1
#define MIN_Y 0
#define MAX_Y NUM_ROOMS - 1

typedef struct {
    int x, y;
} ghost_t;

ghost_t ghosts[NUM_GHOSTS];
int rooms[NUM_ROOMS][NUM_ROOMS];

void init_house() {
    int i, j;

    for (i = 0; i < NUM_ROOMS; i++) {
        for (j = 0; j < NUM_ROOMS; j++) {
            rooms[i][j] = 0;
        }
    }

    for (i = 0; i < NUM_GHOSTS; i++) {
        do {
            ghosts[i].x = rand() % (NUM_ROOMS);
            ghosts[i].y = rand() % (NUM_ROOMS);
        } while (rooms[ghosts[i].x][ghosts[i].y] != 0);

        rooms[ghosts[i].x][ghosts[i].y] = i + 1;
    }
}

void print_house() {
    int i, j;

    for (i = 0; i < NUM_ROOMS; i++) {
        for (j = 0; j < NUM_ROOMS; j++) {
            if (rooms[i][j] == 0) {
                printf(" . ");
            } else {
                printf(" G%d ", rooms[i][j]);
            }
        }
        printf("\n");
    }
}

int main() {
    int choice;
    srand(time(NULL));

    init_house();
    print_house();

    while (1) {
        printf("\nPress a number from 0 to %d to move to that room\n", NUM_ROOMS - 1);
        scanf("%d", &choice);

        if (choice >= 0 && choice < NUM_ROOMS) {
            printf("You entered room %d\n", choice);
            rooms[choice][choice] = -1;
            for (int i = 0; i < NUM_GHOSTS; i++) {
                if (ghosts[i].x == choice && ghosts[i].y == choice) {
                    printf("A ghost appeared!\n");
                    rooms[ghosts[i].x][ghosts[i].y] = i + 1;
                    break;
                }
            }
            print_house();
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}