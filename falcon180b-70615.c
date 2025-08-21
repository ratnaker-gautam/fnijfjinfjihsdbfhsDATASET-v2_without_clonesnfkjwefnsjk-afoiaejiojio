//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: multivariable
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

//Defining the structure of a Maze
typedef struct {
    int rows;
    int cols;
    int start_row;
    int start_col;
    int end_row;
    int end_col;
    int walls[100][100]; //2D Array to hold the maze walls
} Maze;

//Function to create a Maze
void create_maze(Maze *maze) {
    int i, j;
    for(i=0; i<maze->rows; i++) {
        for(j=0; j<maze->cols; j++) {
            maze->walls[i][j] = 1; //1 represents a wall
        }
    }
    //Set the start and end points
    maze->walls[maze->start_row][maze->start_col] = 0;
    maze->walls[maze->end_row][maze->end_col] = 0;
}

//Function to solve the Maze using a recursive backtracking algorithm
void solve_maze(Maze *maze, int row, int col) {
    //Check if we have reached the end point
    if(row == maze->end_row && col == maze->end_col) {
        return;
    }
    //Find the next possible move
    int next_row, next_col;
    if(row > 0 && maze->walls[row-1][col] == 0) {
        next_row = row-1;
        next_col = col;
    }
    else if(row < maze->rows-1 && maze->walls[row+1][col] == 0) {
        next_row = row+1;
        next_col = col;
    }
    else if(col > 0 && maze->walls[row][col-1] == 0) {
        next_row = row;
        next_col = col-1;
    }
    else if(col < maze->cols-1 && maze->walls[row][col+1] == 0) {
        next_row = row;
        next_col = col+1;
    }
    //Check if there is a valid move
    if(next_row == -1 && next_col == -1) {
        return;
    }
    //Make the move and check if it leads to the end point
    maze->walls[row][col] = 0;
    solve_maze(maze, next_row, next_col);
    //Backtrack if the move does not lead to the end point
    maze->walls[row][col] = 1;
}

//Function to print the Maze solution
void print_maze_solution(Maze *maze) {
    int i, j;
    for(i=0; i<maze->rows; i++) {
        for(j=0; j<maze->cols; j++) {
            if(maze->walls[i][j] == 0) {
                printf(" ");
            }
            else {
                printf("#");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    Maze maze;
    maze.rows = 10;
    maze.cols = 10;
    maze.start_row = 0;
    maze.start_col = 0;
    maze.end_row = maze.rows-1;
    maze.end_col = maze.cols-1;
    create_maze(&maze);
    solve_maze(&maze, maze.start_row, maze.start_col);
    print_maze_solution(&maze);
    return 0;
}