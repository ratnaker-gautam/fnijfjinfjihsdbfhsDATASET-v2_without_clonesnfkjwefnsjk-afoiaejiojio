//Falcon-180B DATASET v1.0 Category: Game ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 10
#define MAX_COLS 10

int main() {
    srand(time(NULL));

    int maze[MAX_ROWS][MAX_COLS] = {0};
    int player_row = 0;
    int player_col = 0;
    int score = 0;

    generate_maze(maze);

    while (1) {
        system("clear");
        print_maze(maze);
        move_player(maze, &player_row, &player_col);
        score++;

        if (player_row == MAX_ROWS - 1 && player_col == MAX_COLS - 1) {
            printf("Congratulations! You won with a score of %d.\n", score);
            break;
        }
    }

    return 0;
}

void generate_maze(int maze[MAX_ROWS][MAX_COLS]) {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            maze[i][j] = rand() % 2;
        }
    }
}

void print_maze(int maze[MAX_ROWS][MAX_COLS]) {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            if (maze[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void move_player(int maze[MAX_ROWS][MAX_COLS], int* player_row, int* player_col) {
    char key;
    scanf("%c", &key);

    switch (key) {
        case 'w':
        case 'W':
            if (*player_row > 0 && maze[*player_row - 1][*player_col] == 0) {
                (*player_row)--;
            }
            break;
        case's':
        case 'S':
            if (*player_row < MAX_ROWS - 1 && maze[*player_row + 1][*player_col] == 0) {
                (*player_row)++;
            }
            break;
        case 'a':
        case 'A':
            if (*player_col > 0 && maze[*player_row][*player_col - 1] == 0) {
                (*player_col)--;
            }
            break;
        case 'd':
        case 'D':
            if (*player_col < MAX_COLS - 1 && maze[*player_row][*player_col + 1] == 0) {
                (*player_col)++;
            }
            break;
        default:
            break;
    }
}