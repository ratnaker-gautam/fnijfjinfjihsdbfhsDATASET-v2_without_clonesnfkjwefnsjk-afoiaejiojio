//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20

char map[ROWS][COLS];
int player_row, player_col;

void generate_map() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            map[i][j] = rand() % 2? '.' : '#';
        }
    }
    map[0][0] = '.';
    map[ROWS - 1][COLS - 1] = '.';
}

void print_map() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

int move(int dir) {
    int new_row = player_row;
    int new_col = player_col;

    switch (dir) {
        case 0: // up
            new_row--;
            break;
        case 1: // right
            new_col++;
            break;
        case 2: // down
            new_row++;
            break;
        case 3: // left
            new_col--;
            break;
    }

    if (new_row >= 0 && new_row < ROWS && new_col >= 0 && new_col < COLS && map[new_row][new_col]!= '#') {
        player_row = new_row;
        player_col = new_col;
        return 1;
    }

    return 0;
}

int main() {
    srand(time(NULL));
    generate_map();

    player_row = 0;
    player_col = 0;

    while (1) {
        system("clear");
        print_map();

        int choice;
        printf("> ");
        scanf("%d", &choice);

        switch (choice) {
            case 0: // quit
                exit(0);
            case 1: // move up
                move(0);
                break;
            case 2: // move right
                move(1);
                break;
            case 3: // move down
                move(2);
                break;
            case 4: // move left
                move(3);
                break;
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}