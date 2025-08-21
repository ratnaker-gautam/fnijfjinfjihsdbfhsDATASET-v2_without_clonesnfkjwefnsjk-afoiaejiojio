//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20

void draw_room(int room[ROWS][COLS]) {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (room[i][j] == 1) {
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

    int room[ROWS][COLS];

    // Initialize the room with empty spaces
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            room[i][j] = 0;
        }
    }

    // Place random walls in the room
    for (int i = 0; i < 50; i++) {
        int x = rand() % ROWS;
        int y = rand() % COLS;

        if (room[x][y] == 0) {
            room[x][y] = 1;
        }
    }

    // Place the player in the room
    room[0][0] = 2;

    // Print the initial state of the room
    printf("Initial state of the haunted house:\n");
    draw_room(room);

    // Allow the player to move around the room
    char command;
    while (1) {
        printf("Enter your command (w/a/s/d): ");
        scanf("%c", &command);

        switch (command) {
        case 'w':
            if (room[0][0] == 2 && room[0 - 1][0] == 0) {
                room[0][0] = 0;
                room[0 - 1][0] = 2;
            }
            break;

        case 'a':
            if (room[0][0] == 2 && room[0][0 + 1] == 0) {
                room[0][0] = 0;
                room[0][0 + 1] = 2;
            }
            break;

        case's':
            if (room[0][0] == 2 && room[0 + 1][0] == 0) {
                room[0][0] = 0;
                room[0 + 1][0] = 2;
            }
            break;

        case 'd':
            if (room[0][0] == 2 && room[0][0 + 1] == 0) {
                room[0][0] = 0;
                room[0][0 + 1] = 2;
            }
            break;

        default:
            printf("Invalid command.\n");
        }

        // Print the updated state of the room
        printf("\nUpdated state of the haunted house:\n");
        draw_room(room);
    }

    return 0;
}