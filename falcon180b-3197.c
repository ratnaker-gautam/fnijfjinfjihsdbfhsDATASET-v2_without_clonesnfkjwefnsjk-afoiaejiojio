//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define HEIGHT 10
#define WIDTH 10

struct Cell{
    int x;
    int y;
    int visited;
};

void generateMaze(char maze[HEIGHT][WIDTH]){
    int i, j;
    for(i=0; i<HEIGHT; i++){
        for(j=0; j<WIDTH; j++){
            maze[i][j] = rand()%2;
        }
    }
}

int canMove(int x, int y, char maze[HEIGHT][WIDTH]){
    if(x<0 || x>=WIDTH || y<0 || y>=HEIGHT)
        return 0;
    if(maze[y][x]==1)
        return 0;
    return 1;
}

void printMaze(char maze[HEIGHT][WIDTH]){
    int i, j;
    for(i=0; i<HEIGHT; i++){
        for(j=0; j<WIDTH; j++){
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int main(int argc, char **argv){
    srand(time(NULL));
    char maze[HEIGHT][WIDTH];
    generateMaze(maze);
    printMaze(maze);
    struct Cell start, end;
    start.x = 0;
    start.y = rand()%HEIGHT;
    start.visited = 1;
    end.x = WIDTH-1;
    end.y = rand()%HEIGHT;
    end.visited = 1;
    int path[HEIGHT*WIDTH];
    int path_length = 0;
    int x, y, i;
    path[path_length++] = start.y*WIDTH+start.x;
    while(1){
        x = rand()%WIDTH;
        y = rand()%HEIGHT;
        if(canMove(x, y, maze) &&!maze[y][x]){
            path[path_length++] = y*WIDTH+x;
            maze[y][x] = 1;
        }
    }
    for(i=0; i<path_length; i++){
        if(i%WIDTH==start.x && path[i]%WIDTH==start.y)
            printf("S");
        else if(i%WIDTH==end.x && path[i]%WIDTH==end.y)
            printf("E");
        else
            printf("%c", maze[path[i]/WIDTH][path[i]%WIDTH]);
    }
    return 0;
}