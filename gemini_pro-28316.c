//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: Ken Thompson
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>
#include<unistd.h>

#define BALL '*'
#define PADDLE '='
#define WALL '|'

int main(void)
{
    int i, j, x, y, dx, dy;
    char grid[25][80];
    srand(time(NULL));
    memset(grid, ' ', sizeof(grid));
    for(i=0; i<25; i++){
        grid[i][0] = grid[i][79] = WALL;
    }
    for(j=0; j<80; j++){
        grid[0][j] = grid[24][j] = WALL;
    }
    x = rand() % 78 + 1; y = rand() % 23 + 1;
    dx = 1; dy = -1;
    int paddle_x = 39;
    while(1){
        system("clear");
        for(i=0; i<25; i++){
            for(j=0; j<80; j++){
                if(i==y && j==x){
                    grid[i][j] = BALL;
                } else if(i==24 && j>=paddle_x && j<paddle_x+10){
                    grid[i][j] = PADDLE;
                } else {
                    grid[i][j] = ' ';
                }
            }
            printf("%s\n", grid[i]);
        }
        x += dx; y += dy;
        if(x==0 || x==79){
            dx = -dx;
        }
        if(y==0 || y==24){
            dy = -dy;
        }
        if(y==24 && x>=paddle_x && x<paddle_x+10){
            dy = -dy;
        }
        usleep(50000);
        char c = getchar();
        if(c=='a' && paddle_x>0){
            paddle_x--;
        } else if(c=='d' && paddle_x<69){
            paddle_x++;
        }
    }
    return 0;
}