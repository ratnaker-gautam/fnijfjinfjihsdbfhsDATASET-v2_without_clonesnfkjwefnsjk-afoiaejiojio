//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: light-weight
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define N 10
#define M 10

void generate_maze(char maze[N][M]);
void print_maze(char maze[N][M]);
void solve_maze(char maze[N][M]);

int main(){
    srand(time(NULL));
    char maze[N][M];
    generate_maze(maze);
    print_maze(maze);
    solve_maze(maze);
    return 0;
}

void generate_maze(char maze[N][M]){
    int x,y;
    for(x=0;x<N;x++){
        for(y=0;y<M;y++){
            maze[x][y]='#';
        }
    }
    int start_x=0;
    int start_y=0;
    int end_x=N-1;
    int end_y=M-1;
    maze[start_x][start_y]='S';
    maze[end_x][end_y]='E';
    int count=0;
    while(count<N*M/4){
        int dir=rand()%4;
        int nx=start_x+dir;
        int ny=start_y+dir;
        if(nx>=0 && nx<N && ny>=0 && ny<M && maze[nx][ny]=='#'){
            maze[nx][ny]=' ';
            maze[start_x][start_y]=' ';
            start_x=nx;
            start_y=ny;
            count++;
        }
    }
}

void print_maze(char maze[N][M]){
    int x,y;
    for(x=0;x<N;x++){
        for(y=0;y<M;y++){
            printf("%c ",maze[x][y]);
        }
        printf("\n");
    }
}

void solve_maze(char maze[N][M]){
    int start_x=0;
    int start_y=0;
    while(maze[start_x][start_y]!='E'){
        if(maze[start_x][start_y]==' '){
            int dir=rand()%4;
            int nx=start_x+dir;
            int ny=start_y+dir;
            if(nx>=0 && nx<N && ny>=0 && ny<M && maze[nx][ny]==' '){
                start_x=nx;
                start_y=ny;
            }
        }
    }
    printf("Maze solved!\n");
}