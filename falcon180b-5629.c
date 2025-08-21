//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 10
#define MAX_COLS 10

void generate_maze(char maze[MAX_ROWS][MAX_COLS]) {
    int row, col;
    for (row = 0; row < MAX_ROWS; row++) {
        for (col = 0; col < MAX_COLS; col++) {
            maze[row][col] = rand() % 2? '.' : '#';
        }
    }

    // Set start and end points
    maze[0][0] = '.';
    maze[MAX_ROWS - 1][MAX_COLS - 1] = 'E';
}

int main() {
    srand(time(NULL));
    char maze[MAX_ROWS][MAX_COLS];
    generate_maze(maze);

    int player_row = 0;
    int player_col = 0;

    while (1) {
        system("clear");
        for (int row = 0; row < MAX_ROWS; row++) {
            for (int col = 0; col < MAX_COLS; col++) {
                printf("%c", maze[row][col]);
            }
            printf("\n");
        }

        char input = getchar();
        switch (input) {
            case 'w':
                if (player_row > 0 && maze[player_row - 1][player_col] == '.') {
                    player_row--;
                }
                break;
            case's':
                if (player_row < MAX_ROWS - 1 && maze[player_row + 1][player_col] == '.') {
                    player_row++;
                }
                break;
            case 'a':
                if (player_col > 0 && maze[player_row][player_col - 1] == '.') {
                    player_col--;
                }
                break;
            case 'd':
                if (player_col < MAX_COLS - 1 && maze[player_row][player_col + 1] == '.') {
                    player_col++;
                }
                break;
            default:
                break;
        }

        if (maze[player_row][player_col] == 'E') {
            printf("You win!\n");
            break;
        }
    }

    return 0;
}