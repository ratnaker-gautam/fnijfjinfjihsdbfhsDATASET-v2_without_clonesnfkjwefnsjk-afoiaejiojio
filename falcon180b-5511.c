//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20
#define WALL '#'
#define DOOR 'D'
#define WINDOW 'W'
#define ROOM 'R'
#define GHOST 'G'

int rooms[ROWS][COLS];
int player_row, player_col;
int num_rooms, num_doors, num_windows;

void generate_maze() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            rooms[i][j] = WALL;
        }
    }
    num_rooms = rand() % 5 + 1;
    for (i = 0; i < num_rooms; i++) {
        int x, y;
        do {
            x = rand() % ROWS;
            y = rand() % COLS;
        } while (rooms[x][y]!= WALL);
        rooms[x][y] = ROOM;
    }
    num_doors = rand() % (ROWS - 2) + 1;
    num_windows = rand() % (COLS - 2) + 1;
    for (i = 0; i < num_doors; i++) {
        int x, y;
        do {
            x = rand() % ROWS;
            y = rand() % COLS;
        } while (rooms[x][y]!= WALL);
        rooms[x][y] = DOOR;
    }
    for (i = 0; i < num_windows; i++) {
        int x, y;
        do {
            x = rand() % ROWS;
            y = rand() % COLS;
        } while (rooms[x][y]!= WALL);
        rooms[x][y] = WINDOW;
    }
    player_row = rand() % ROWS;
    player_col = rand() % COLS;
    while (rooms[player_row][player_col]!= ROOM) {
        player_row = rand() % ROWS;
        player_col = rand() % COLS;
    }
    rooms[player_row][player_col] = GHOST;
}

void print_maze(int row, int col) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (i == row && j == col) {
                printf("@");
            } else if (i == row && j == col + 1) {
                printf("|");
            } else if (i == row + 1 && j == col) {
                printf("-");
            } else if (i == row + 1 && j == col + 1) {
                printf("\\");
            } else {
                printf("%c", rooms[i][j]);
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    generate_maze();
    print_maze(player_row, player_col);
    return 0;
}