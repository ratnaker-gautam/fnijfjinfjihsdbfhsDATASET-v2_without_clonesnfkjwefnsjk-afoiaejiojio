//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20

void generateMaze(char maze[SIZE][SIZE]){
    int i,j;
    for(i=0;i<SIZE;i++){
        for(j=0;j<SIZE;j++){
            maze[i][j] = rand() % 2;
        }
    }
}

void printMaze(char maze[SIZE][SIZE]){
    int i,j;
    for(i=0;i<SIZE;i++){
        for(j=0;j<SIZE;j++){
            printf("%c",maze[i][j] + '0');
        }
        printf("\n");
    }
}

int countNeighbors(int x,int y,char maze[SIZE][SIZE]){
    int count = 0;
    if(maze[x-1][y] == 0)
        count++;
    if(maze[x+1][y] == 0)
        count++;
    if(maze[x][y-1] == 0)
        count++;
    if(maze[x][y+1] == 0)
        count++;
    return count;
}

void solveMaze(char maze[SIZE][SIZE]){
    int i,j;
    for(i=0;i<SIZE;i++){
        for(j=0;j<SIZE;j++){
            if(maze[i][j] == 1){
                int neighbors = countNeighbors(i,j,maze);
                if(neighbors == 1){
                    maze[i][j] = 'X';
                }
            }
        }
    }
}

int main(){
    srand(time(NULL));
    char maze[SIZE][SIZE];
    generateMaze(maze);
    printMaze(maze);
    solveMaze(maze);
    printMaze(maze);
    return 0;
}