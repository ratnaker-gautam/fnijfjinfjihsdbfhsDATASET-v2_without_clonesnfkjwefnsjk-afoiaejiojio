//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20

void print_house(int house[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (house[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void generate_house(int house[ROWS][COLS]) {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            house[i][j] = rand() % 2;
        }
    }
}

void move_player(int player_row, int player_col, int direction, int house[ROWS][COLS]) {
    int new_row = player_row;
    int new_col = player_col;

    switch (direction) {
        case 1: // Up
            new_row--;
            break;
        case 2: // Down
            new_row++;
            break;
        case 3: // Left
            new_col--;
            break;
        case 4: // Right
            new_col++;
            break;
    }

    if (new_row >= 0 && new_row < ROWS && new_col >= 0 && new_col < COLS && house[new_row][new_col] == 0) {
        house[player_row][player_col] = 0;
        house[new_row][new_col] = 1;
        player_row = new_row;
        player_col = new_col;
    }
}

int main() {
    int house[ROWS][COLS];
    generate_house(house);

    int player_row = 0;
    int player_col = 0;

    while (1) {
        system("clear");
        print_house(house);

        int choice;
        printf("\nWhat would you like to do?\n1. Move\n2. Quit\n");
        scanf("%d", &choice);

        if (choice == 1) {
            int direction;
            printf("Enter direction (1-Up, 2-Down, 3-Left, 4-Right): ");
            scanf("%d", &direction);
            move_player(player_row, player_col, direction, house);
        } else if (choice == 2) {
            break;
        } else {
            printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}