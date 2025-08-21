//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define BOX_SIZE 4
#define BOX_COLOR " "
#define ROBOT_COLOR "R"

// Function to draw the maze
void draw_maze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to generate a random maze
void generate_maze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = rand() % 2? BOX_COLOR : " ";
        }
    }
}

// Function to move the robot
void move_robot(int *x, int *y, char direction) {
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
    }
}

// Function to check if the robot has reached the end of the maze
int check_end(int x, int y) {
    return (x == WIDTH - 1 && y == HEIGHT - 1);
}

// Function to check if the robot has hit a wall
int check_wall(char maze[HEIGHT][WIDTH], int x, int y) {
    return (maze[y][x] == BOX_COLOR);
}

int main() {
    srand(time(NULL));
    char maze[HEIGHT][WIDTH];
    generate_maze(maze);
    int robot_x = 0, robot_y = 0;
    char direction = 'w';

    while (!check_end(robot_x, robot_y)) {
        system("clear");
        draw_maze(maze);
        printf("Robot: %c\n", ROBOT_COLOR);
        printf("Direction: %c\n", direction);
        move_robot(&robot_x, &robot_y, direction);
        if (check_wall(maze, robot_x, robot_y)) {
            direction = (direction + 1) % 4;
        }
    }

    printf("Congratulations! You have reached the end of the maze.\n");
    return 0;
}