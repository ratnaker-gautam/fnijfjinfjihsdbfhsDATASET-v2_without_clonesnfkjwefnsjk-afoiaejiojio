//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: medieval
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

typedef struct{
    int x;
    int y;
}Point;

void generateMaze(char maze[10][10],int startX,int startY){
    int x,y;
    for(x=0;x<10;x++){
        for(y=0;y<10;y++){
            maze[x][y]='#';
        }
    }
    maze[startX][startY]='S';
    maze[0][9]='E';
}

void printMaze(char maze[10][10]){
    int x,y;
    for(x=0;x<10;x++){
        for(y=0;y<10;y++){
            printf("%c ",maze[x][y]);
        }
        printf("\n");
    }
}

int validMove(int x,int y,char maze[10][10]){
    if(x>=0 && x<10 && y>=0 && y<10 && maze[x][y]!='#')
        return 1;
    return 0;
}

void solveMaze(char maze[10][10],int startX,int startY){
    int x=startX,y=startY,dx=0,dy=0;
    while(1){
        system("clear");
        printMaze(maze);
        printf("Current position: (%d,%d)\n",x,y);
        if(maze[x][y]=='E'){
            printf("You have reached the end!\n");
            break;
        }
        getchar();
        if(validMove(x+dx,y+dy,maze)){
            maze[x][y]='.';
            x+=dx;
            y+=dy;
        }else{
            dx=-dx;
            dy=-dy;
        }
    }
}

int main(){
    srand(time(NULL));
    int startX=rand()%10,startY=rand()%10;
    char maze[10][10];
    generateMaze(maze,startX,startY);
    solveMaze(maze,startX,startY);
    return 0;
}