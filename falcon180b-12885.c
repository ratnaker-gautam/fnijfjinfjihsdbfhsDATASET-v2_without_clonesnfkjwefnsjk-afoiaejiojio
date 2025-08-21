//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 10
#define NUM_COLS 10
#define START_X 0
#define START_Y 0
#define END_X 9
#define END_Y 9

void generate_maze(int maze[NUM_ROWS][NUM_COLS]){
    int i, j;
    for(i=0; i<NUM_ROWS; i++){
        for(j=0; j<NUM_COLS; j++){
            maze[i][j] = rand()%2;
        }
    }
}

void print_maze(int maze[NUM_ROWS][NUM_COLS]){
    int i, j;
    for(i=0; i<NUM_ROWS; i++){
        for(j=0; j<NUM_COLS; j++){
            if(maze[i][j] == 0){
                printf("  ");
            }
            else{
                printf("X ");
            }
        }
        printf("\n");
    }
}

void find_path(int maze[NUM_ROWS][NUM_COLS], int path[NUM_ROWS][NUM_COLS], int start_x, int start_y, int end_x, int end_y){
    int q[1000];
    int front = 0, rear = 0;
    int x, y, i, j;
    q[rear++] = start_x*NUM_COLS + start_y;

    while(front < rear){
        x = q[front]/NUM_COLS;
        y = q[front]%NUM_COLS;
        front++;

        if(x == end_x && y == end_y){
            printf("Path found!\n");
            for(i=0; i<NUM_ROWS; i++){
                for(j=0; j<NUM_COLS; j++){
                    if(path[i][j] == 1){
                        printf("* ");
                    }
                    else{
                        printf("  ");
                    }
                }
                printf("\n");
            }
            exit(0);
        }

        if(x < 0 || x >= NUM_ROWS || y < 0 || y >= NUM_COLS || maze[x][y] == 1){
            continue;
        }

        if(maze[x][y] == 0){
            q[rear++] = x*NUM_COLS + y;
        }
        else{
            path[x][y] = 1;
        }

        if(x > 0 && maze[x-1][y] == 0){
            q[rear++] = (x-1)*NUM_COLS + y;
        }

        if(x < NUM_ROWS-1 && maze[x+1][y] == 0){
            q[rear++] = (x+1)*NUM_COLS + y;
        }

        if(y > 0 && maze[x][y-1] == 0){
            q[rear++] = x*NUM_COLS + y-1;
        }

        if(y < NUM_COLS-1 && maze[x][y+1] == 0){
            q[rear++] = x*NUM_COLS + y+1;
        }
    }

    printf("No path found.\n");
}

int main(){
    int maze[NUM_ROWS][NUM_COLS];
    int path[NUM_ROWS][NUM_COLS];
    srand(time(NULL));
    generate_maze(maze);
    print_maze(maze);
    find_path(maze, path, START_X, START_Y, END_X, END_Y);
    return 0;
}