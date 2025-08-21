//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define START_X 0
#define START_Y 0
#define END_X 19
#define END_Y 9

void print_maze(char maze[HEIGHT][WIDTH]);
void generate_maze(char maze[HEIGHT][WIDTH]);
int check_win(int x, int y);
void move(int *x, int *y, char direction);

int main() {
    srand(time(NULL));
    char maze[HEIGHT][WIDTH];
    generate_maze(maze);
    print_maze(maze);

    int player_x = START_X;
    int player_y = START_Y;

    while (!check_win(player_x, player_y)) {
        char input;
        printf("Enter your move (w/a/s/d): ");
        scanf(" %c", &input);
        move(&player_x, &player_y, input);
        print_maze(maze);
    }

    printf("Congratulations! You've reached the end of the maze.\n");
    return 0;
}

void print_maze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

void generate_maze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }

    // Set start and end points
    maze[START_Y][START_X] = '.';
    maze[END_Y][END_X] = 'E';
}

int check_win(int x, int y) {
    return x == END_X && y == END_Y;
}

void move(int *x, int *y, char direction) {
    switch (direction) {
        case 'w':
            (*y)--;
            break;
        case 'a':
            (*x)--;
            break;
        case's':
            (*y)++;
            break;
        case 'd':
            (*x)++;
            break;
        default:
            break;
    }
}