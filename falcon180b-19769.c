//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: imaginative
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define MAX 21
#define MAX_ATTEMPTS 1000

struct cell{
    int x, y;
    int visited;
};

void create_maze(int maze[MAX][MAX]){
    int i, j;
    for(i=0; i<MAX; i++){
        for(j=0; j<MAX; j++){
            maze[i][j] = 1;
        }
    }
    int x = rand() % MAX;
    int y = rand() % MAX;
    maze[x][y] = 0;
    struct cell start_cell = {x, y, 0};
    struct cell current_cell = start_cell;
    while(current_cell.visited!= 1){
        int directions[4] = {0, 1, 0, -1};
        int random_direction = rand() % 4;
        current_cell.x += directions[random_direction];
        current_cell.y += directions[random_direction + 1];
        if(current_cell.x >= 0 && current_cell.x < MAX && current_cell.y >= 0 && current_cell.y < MAX && maze[current_cell.x][current_cell.y] == 1){
            maze[current_cell.x][current_cell.y] = 0;
            current_cell.visited = 1;
        }
    }
}

void print_maze(int maze[MAX][MAX]){
    int i, j;
    for(i=0; i<MAX; i++){
        for(j=0; j<MAX; j++){
            if(maze[i][j] == 1){
                printf("X ");
            }
            else{
                printf("  ");
            }
        }
        printf("\n");
    }
}

int main(){
    srand(time(NULL));
    int maze[MAX][MAX];
    create_maze(maze);
    print_maze(maze);
    return 0;
}