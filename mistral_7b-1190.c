//MISTRAL-7B DATASET v1.0 Category: Haunted House Simulator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#define ROWS 10
#define COLS 10

typedef struct {
    int haunt_level;
    bool is_occupied;
} room;

void print_house(room house[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%s ", (house[i][j].is_occupied ? "O" : "."));
            if (j < COLS - 1)
                printf("|");
        }
        printf("\n");
        if (i < ROWS - 1) {
            for (int j = 0; j < COLS; j++) {
                printf("%d ", house[i][j].haunt_level);
            }
            printf("\n");
        }
    }
}

void haunt_encounter(int *scare_level, int *num_haunts, room house[ROWS][COLS]) {
    int total_haunt_level = 0;
    int num_rooms_entered = 0;

    while (*scare_level < 10 && num_rooms_entered < 10) {
        int x, y;
        bool valid_room = false;

        do {
            x = rand() % ROWS;
            y = rand() % COLS;

            if (!house[x][y].is_occupied) {
                valid_room = true;
            }
        } while (!valid_room);

        total_haunt_level += house[x][y].haunt_level;
        house[x][y].is_occupied = true;
        (*num_haunts)++;
        num_rooms_entered++;
    }

    *scare_level = total_haunt_level;
}

int main() {
    srand(time(NULL));

    room house[ROWS][COLS];

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            house[i][j].haunt_level = rand() % 5 + 1;
            house[i][j].is_occupied = false;
        }
    }

    int scare_level = 0;
    int num_haunts = 0;

    haunt_encounter(&scare_level, &num_haunts, house);

    print_house(house);

    printf("Scare level: %d\nNumber of haunts encountered: %d\n", scare_level, num_haunts);

    return 0;
}