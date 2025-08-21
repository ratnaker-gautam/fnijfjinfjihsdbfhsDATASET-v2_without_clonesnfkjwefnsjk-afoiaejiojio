//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20

void draw_room(int room[ROWS][COLS]) {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            printf("%c", room[i][j]);
        }
        printf("\n");
    }
}

void generate_maze(int room[ROWS][COLS]) {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            room[i][j] = rand() % 2? '.' : '#';
        }
    }
}

void shift_maze(int room[ROWS][COLS]) {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            if (room[i][j] == '.') {
                room[i][j] = '#';
            } else {
                room[i][j] = '.';
            }
        }
    }
}

int main() {
    srand(time(NULL));

    int room[ROWS][COLS];
    generate_maze(room);

    while (1) {
        draw_room(room);
        printf("Press's' to shift the maze.\n");
        char c = getchar();
        if (c =='s' || c == 'S') {
            shift_maze(room);
        }
    }

    return 0;
}