//Falcon-180B DATASET v1.0 Category: Pac-Man Game Clone ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10
#define M 10
#define EMPTY '.'
#define WALL '#'
#define PACMAN '@'
#define FOOD '*'

// Function to initialize game
void init_game() {
    int i, j;
    char maze[N][M];
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            maze[i][j] = WALL;
        }
    }
    maze[0][0] = FOOD;
    maze[0][M - 1] = FOOD;
    maze[N - 1][0] = FOOD;
    maze[N - 1][M - 1] = FOOD;
    srand(time(NULL));
    int x = rand() % N;
    int y = rand() % M;
    while (maze[x][y]!= EMPTY) {
        x = rand() % N;
        y = rand() % M;
    }
    maze[x][y] = PACMAN;
}

// Function to print maze
void print_maze(char maze[N][M]) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to check if game is over
int game_over(char maze[N][M], int x, int y) {
    if (maze[x][y] == WALL) {
        return 1;
    }
    if (maze[x][y] == FOOD) {
        return 0;
    }
    return 0;
}

// Function to move pacman
void move_pacman(char maze[N][M], int *x, int *y, int dx, int dy) {
    int nx, ny;
    nx = *x + dx;
    ny = *y + dy;
    if (nx >= 0 && nx < N && ny >= 0 && ny < M && maze[nx][ny] == EMPTY) {
        *x = nx;
        *y = ny;
    }
}

// Function to check if all food is eaten
int all_food_eaten(char maze[N][M]) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            if (maze[i][j] == FOOD) {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    char maze[N][M];
    int score = 0;
    int x = 0, y = 0;
    init_game();
    while (!game_over(maze, x, y)) {
        print_maze(maze);
        printf("Score: %d\n", score);
        int ch;
        scanf("%d", &ch);
        move_pacman(maze, &x, &y, 0, ch);
        if (all_food_eaten(maze)) {
            score++;
            init_game();
        }
    }
    printf("Game over! Final score: %d\n", score);
    return 0;
}