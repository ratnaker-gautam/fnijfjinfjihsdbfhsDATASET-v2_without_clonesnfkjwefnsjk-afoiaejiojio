//MISTRAL-7B DATASET v1.0 Category: Terminal Based Game ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define WIDTH 21
#define HEIGHT 21

typedef struct{
    int x, y;
}pos;

char maze[WIDTH][HEIGHT];

int visit(int x, int y){
    if(x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
        return 0;

    if(maze[x][y] == 1){
        maze[x][y] = 0;
        visit(x + 1, y);
        visit(x - 1, y);
        visit(x, y + 1);
        visit(x, y - 1);
        return 1;
    }

    return 0;
}

void printmaze(){
    int i, j;

    for(i = 0; i < WIDTH; i++)
        for(j = 0; j < HEIGHT; j++)
            printf("%c", maze[i][j] == 0 ? '#' : ' ');
}

int main(int argc, char *argv[])
{
    srand(time(NULL));

    for(int i = 0; i < WIDTH; i++)
        for(int j = 0; j < HEIGHT; j++)
            maze[i][j] = 1;

    pos start = {rand() % WIDTH, rand() % HEIGHT};
    maze[start.x][start.y] = 0;

    visit(start.x, start.y);

    system("clear");
    printmaze();

    while(1);

    return 0;
}