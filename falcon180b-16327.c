//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20

void draw_house(int player_row, int player_col) {
    int i, j;
    for(i=0; i<ROWS; i++) {
        for(j=0; j<COLS; j++) {
            if(i == player_row && j == player_col) {
                printf("@");
            } else if(i == player_row - 1 || i == player_row + 1 || j == player_col - 1 || j == player_col + 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void move_player(int *player_row, int *player_col, int direction) {
    switch(direction) {
        case 0: // Up
            (*player_row)--;
            break;
        case 1: // Down
            (*player_row)++;
            break;
        case 2: // Left
            (*player_col)--;
            break;
        case 3: // Right
            (*player_col)++;
            break;
        default:
            break;
    }
}

int main() {
    srand(time(NULL));
    int player_row = ROWS / 2;
    int player_col = COLS / 2;
    int ghost_row = 0;
    int ghost_col = 0;
    int score = 0;
    int game_over = 0;

    while(!game_over) {
        system("clear");
        draw_house(player_row, player_col);
        printf("Score: %d\n", score);

        int direction = rand() % 4;
        move_player(&ghost_row, &ghost_col, direction);

        if(ghost_row == player_row && ghost_col == player_col) {
            game_over = 1;
        }

        if(game_over) {
            printf("Game Over!\n");
        } else {
            printf("Press any key to continue...\n");
            getchar();
        }
    }

    return 0;
}