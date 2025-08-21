//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

typedef struct{
    int x;
    int y;
} Point;

int main(){
    //initialize the game
    Point ball = {100, 100};
    Point paddle = {100, 200};
    Point brick = {100, 200};
    
    //initialize the score
    int score = 0;
    int level = 1;
    
    //initialize the ball's speed
    int speed = 5;
    
    //set up the colors
    int red = 1;
    int green = 2;
    int blue = 3;
    
    //main game loop
    while(1){
        //draw the game
        printf("Level %d - Score: %d\n", level, score);
        printf("Brick: %d,%d\n", brick.x, brick.y);
        printf("Ball: %d,%d\n", ball.x, ball.y);
        printf("Paddle: %d,%d\n", paddle.x, paddle.y);
        
        //move the ball
        ball.y -= speed;
        
        //check for ball collision with brick
        if(ball.x <= 0 || ball.x >= 300 || ball.y <= 0 || ball.y >= 300)
            speed = -speed;
        
        //check for ball collision with paddle
        if(ball.x <= paddle.x && ball.y <= paddle.y && ball.x >= paddle.x && ball.y >= paddle.y)
            speed *= -1;
        
        //check for ball collision with brick
        if(ball.x <= brick.x && ball.x >= brick.x + 50 && ball.y <= brick.y && ball.y >= brick.y - 50){
            score += 1;
            brick.y += 10;
            speed *= -1;
            brick.x = (rand() % 300);
            brick.y = (rand() % 300);
            level += 1;
        }
        
        //check for paddle collision with brick
        if(paddle.x <= brick.x && paddle.x >= brick.x + 50 && paddle.y <= brick.y && paddle.y >= brick.y - 50){
            brick.y += 10;
            brick.x = (rand() % 300);
            brick.y = (rand() % 300);
            level += 1;
        }
        
        //sleep for 10 milliseconds
        sleep(10);
    }
}