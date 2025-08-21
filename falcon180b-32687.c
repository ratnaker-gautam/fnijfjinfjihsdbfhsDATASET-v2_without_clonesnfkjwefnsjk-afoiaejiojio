//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20

void draw_house(int house[ROWS][COLS]) {
    int i, j;
    for(i = 0; i < ROWS; i++) {
        for(j = 0; j < COLS; j++) {
            printf(" %c ", house[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    int house[ROWS][COLS];
    int player_row = 0, player_col = 0;

    for(int i = 0; i < ROWS; i++) {
        for(int j = 0; j < COLS; j++) {
            house[i][j] = rand() % 2; // 0 for wall, 1 for path
        }
    }

    house[0][0] = 1; // entrance

    while(1) {
        system("clear");
        draw_house(house);
        printf("You are at (%d, %d)\n", player_row, player_col);

        char input;
        scanf("%c", &input);

        switch(input) {
            case 'w':
                if(player_row > 0 && house[player_row - 1][player_col] == 1) {
                    player_row--;
                }
                break;
            case's':
                if(player_row < ROWS - 1 && house[player_row + 1][player_col] == 1) {
                    player_row++;
                }
                break;
            case 'a':
                if(player_col > 0 && house[player_row][player_col - 1] == 1) {
                    player_col--;
                }
                break;
            case 'd':
                if(player_col < COLS - 1 && house[player_row][player_col + 1] == 1) {
                    player_col++;
                }
                break;
            default:
                break;
        }

        if(house[player_row][player_col] == 0) {
            printf("You hit a wall!\n");
        } else if(player_row == ROWS - 1 && player_col == COLS - 1) {
            printf("Congratulations! You escaped the haunted house!\n");
            break;
        }
    }

    return 0;
}