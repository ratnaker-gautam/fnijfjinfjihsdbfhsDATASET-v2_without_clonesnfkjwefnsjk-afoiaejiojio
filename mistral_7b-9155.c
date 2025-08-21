//MISTRAL-7B DATASET v1.0 Category: Maze Route Finder ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>
#include <time.h>
#define WIDTH 21
#define HEIGHT 11
#define MIDX (WIDTH/2)
#define MIDY (HEIGHT/2)

typedef struct{
    int x, y;
}point;

int maze[WIDTH][HEIGHT];
point stack[WIDTH*HEIGHT];
int top;

void push(point p){
    stack[top++] = p;
}

point pop(){
    return stack[--top];
}

bool is_valid(int x, int y){
    if(x<0 || x>=WIDTH || y<0 || y>=HEIGHT || maze[x][y]==0)
        return false;
    return true;
}

void dfs(int x, int y){
    maze[x][y] = 2;
    point next;
    int dx[] = {1,1,1,0,0,-1,-1,-1};
    int dy[] = {1,0,-1,1,-1,1,0,-1};

    for(int i=0;i<8;i++){
        next.x = x+dx[i];
        next.y = y+dy[i];
        if(is_valid(next.x,next.y) && maze[next.x][next.y]==1){
            push(next);
            dfs(next.x,next.y);
        }
    }
}

void print_maze(){
    for(int i=0;i<WIDTH;i++){
        for(int j=0;j<HEIGHT;j++){
            if(maze[i][j]==1)
                printf(".");
            else if(maze[i][j]==2)
                printf("#");
            else
                printf(" ");
        }
        printf("\n");
    }
}

int main(){
    srand(time(NULL));

    for(int i=0;i<WIDTH;i++)
        for(int j=0;j<HEIGHT;j++)
            maze[i][j] = rand()%2;

    maze[MIDX][MIDY] = 2;
    push((point){MIDX,MIDY});
    dfs(MIDX,MIDY);

    printf("Solution:\n");
    print_maze();

    return 0;
}