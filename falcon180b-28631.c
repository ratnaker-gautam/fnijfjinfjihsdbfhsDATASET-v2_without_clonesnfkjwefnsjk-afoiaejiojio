//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30

char maze[ROWS][COLS]; // maze array to store maze

void generate_maze(void) {
    int x, y;
    for (x = 0; x < ROWS; x++) {
        for (y = 0; y < COLS; y++) {
            maze[x][y] = rand() % 2 == 0? '.' : '#'; // randomly generate walls and spaces
        }
    }

    // set start and end points
    maze[0][0] = '.';
    maze[ROWS - 1][COLS - 1] = '$';
}

void print_maze(void) {
    int x, y;
    for (y = 0; y < ROWS; y++) {
        for (x = 0; x < COLS; x++) {
            printf("%c", maze[y][x]);
        }
        printf("\n");
    }
}

int main(void) {
    srand(time(NULL)); // seed random number generator
    generate_maze();
    print_maze();

    int player_x = 0, player_y = 0; // initialize player position
    char move;

    while (1) {
        move = getchar(); // get player input

        switch (move) {
            case 'w':
                if (player_y > 0 && maze[player_y - 1][player_x] == '.') {
                    player_y--;
                }
                break;
            case's':
                if (player_y < ROWS - 1 && maze[player_y + 1][player_x] == '.') {
                    player_y++;
                }
                break;
            case 'a':
                if (player_x > 0 && maze[player_y][player_x - 1] == '.') {
                    player_x--;
                }
                break;
            case 'd':
                if (player_x < COLS - 1 && maze[player_y][player_x + 1] == '.') {
                    player_x++;
                }
                break;
            default:
                break;
        }

        if (maze[player_y][player_x] == '$') {
            printf("You win!\n");
            break;
        }

        print_maze();
    }

    return 0;
}