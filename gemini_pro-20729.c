//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: Cryptic
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

char *grid[10][10];
int moves = 0;

void print_grid() {
    for(int i=0; i<10; i++) {
        for(int j=0; j<10; j++) {
            printf("%s", grid[i][j]);
        }
        printf("\n");
    }
}

int check_win() {
    int i, j;
    for(i=0; i<10; i++) {
        for(j=0; j<10; j++) {
            if(grid[i][j][0] == 'X') {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    for(int i=0; i<10; i++) {
        for(int j=0; j<10; j++) {
            grid[i][j] = malloc(5);
        }
    }

    for(int i=0; i<10; i++) {
        for(int j=0; j<10; j++) {
            if(i==0 || i==9 || j==0 || j==9) {
                strcpy(grid[i][j], "####");
            } else {
                strcpy(grid[i][j], "    ");
            }
        }
    }

    grid[1][1][0] = 'X';
    grid[8][8][0] = 'O';

    while(!check_win()) {
        int x, y;
        printf("Enter your move (row, col): ");
        scanf("%d %d", &x, &y);

        if(grid[x][y][0] == ' ') {
            grid[x][y][0] = 'X';
            moves++;
        }

        int bot_x, bot_y;
        do {
            bot_x = rand() % 9 + 1;
            bot_y = rand() % 9 + 1;
        } while(grid[bot_x][bot_y][0] != ' ');

        grid[bot_x][bot_y][0] = 'O';
        moves++;

        print_grid();

        if(check_win()) {
            printf("You win! (%d moves)\n", moves);
        }
    }

    return 0;
}