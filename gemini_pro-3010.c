//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10 // Maze dimensions

// Data structures
typedef struct{
    int x, y;
}Pos;
typedef struct{
    Pos pos;
    int visited;
}Cell;

// Function Declarations
void initMaze(Cell maze[N][N]);
void generateMaze(Cell maze[N][N]);
void printMaze(Cell maze[N][N]);
int validMove(Cell maze[N][N], Pos pos);

int main(){
    Cell maze[N][N];
    initMaze(maze);
    generateMaze(maze);
    printMaze(maze);
    return 0;
}

void initMaze(Cell maze[N][N]){
    for(int i=0; i<N; i++){
        for(int j=0; j<N; j++){
            maze[i][j].pos.x = i;
            maze[i][j].pos.y = j;
            maze[i][j].visited = 0;
        }
    }
}

void generateMaze(Cell maze[N][N]){
    srand(time(NULL));
    Pos pos = {0, 0};
    maze[pos.x][pos.y].visited = 1;
    while(1){
        int dirs[] = {0, 1, 2, 3};
        for(int i=0; i<4; i++){
            int idx = rand() % 4;
            int tmp = dirs[i];
            dirs[i] = dirs[idx];
            dirs[idx] = tmp;
        }
        int found = 0;
        for(int i=0; i<4; i++){
            switch(dirs[i]){
                case 0:
                    if(pos.x>0 && !maze[pos.x-1][pos.y].visited){
                        maze[pos.x-1][pos.y].visited = 1;
                        pos.x -= 1;
                        found = 1;
                        break;
                    }
                    break;
                case 1:
                    if(pos.y<N-1 && !maze[pos.x][pos.y+1].visited){
                        maze[pos.x][pos.y+1].visited = 1;
                        pos.y += 1;
                        found = 1;
                        break;
                    }
                    break;
                case 2:
                    if(pos.x<N-1 && !maze[pos.x+1][pos.y].visited){
                        maze[pos.x+1][pos.y].visited = 1;
                        pos.x += 1;
                        found = 1;
                        break;
                    }
                    break;
                case 3:
                    if(pos.y>0 && !maze[pos.x][pos.y-1].visited){
                        maze[pos.x][pos.y-1].visited = 1;
                        pos.y -= 1;
                        found = 1;
                        break;
                    }
                    break;
            }
            if(found) break;
        }
        if(!found) break;
    }
}

void printMaze(Cell maze[N][N]){
    for(int i=0; i<N; i++){
        for(int j=0; j<N; j++){
            if(maze[i][j].visited)
                printf("  ");
            else
                printf("##");
        }
        printf("\n");
    }
}

int validMove(Cell maze[N][N], Pos pos){
    return pos.x>=0 && pos.x<N && pos.y>=0 && pos.y<N && !maze[pos.x][pos.y].visited;
}