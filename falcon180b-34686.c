//Falcon-180B DATASET v1.0 Category: Table Game ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define HEIGHT 10
#define WIDTH 10
#define NUM_MINES 10

char board[HEIGHT][WIDTH];
bool mine[HEIGHT][WIDTH];
int num_mines_left;

void init_board() {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            board[i][j] = '*';
            mine[i][j] = false;
        }
    }
    num_mines_left = NUM_MINES;
}

void place_mines() {
    srand(time(NULL));
    for(int i = 0; i < NUM_MINES; i++) {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;
        while(mine[x][y]) {
            x = rand() % HEIGHT;
            y = rand() % WIDTH;
        }
        mine[x][y] = true;
        num_mines_left--;
    }
}

void print_board() {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            if(mine[i][j]) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    init_board();
    place_mines();
    print_board();

    int x, y;
    while(true) {
        printf("Enter the coordinates of the cell you want to reveal: ");
        scanf("%d %d", &x, &y);
        if(x < 0 || x >= HEIGHT || y < 0 || y >= WIDTH) {
            printf("Invalid coordinates.\n");
        } else if(mine[x][y]) {
            printf("You hit a mine! Game over.\n");
            break;
        } else if(num_mines_left == 0) {
            printf("You won the game!\n");
            break;
        } else {
            if(mine[x][y-1]) {
                printf("There is a mine to the left.\n");
            } else if(mine[x][y+1]) {
                printf("There is a mine to the right.\n");
            } else if(mine[x-1][y]) {
                printf("There is a mine above.\n");
            } else if(mine[x+1][y]) {
                printf("There is a mine below.\n");
            } else {
                printf("There are no mines adjacent to this cell.\n");
            }
        }
    }

    return 0;
}