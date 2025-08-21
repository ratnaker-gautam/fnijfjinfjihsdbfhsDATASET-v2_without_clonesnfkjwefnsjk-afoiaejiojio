//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: dynamic
#include <stdio.h>

int main() {
    int score = 0;
    int paddle_x = 40;
    int paddle_y = 40;
    int ball_x = 100;
    int ball_y = 100;
    int paddle_v = 5;
    int ball_v = 3;
    int screen_width = 200;
    int screen_height = 200;
    
    while (score < 10) {
        printf("Score: %d\n", score);
        
        // Update ball position
        ball_x += ball_v;
        ball_y += ball_v;
        
        // Check if ball hits the top or bottom of the screen
        if (ball_x < 0 || ball_x > screen_width - 1 || ball_y < 0 || ball_y > screen_height - 1) {
            ball_v *= -1;
            printf("Ball Bounced!\n");
        }
        
        // Update paddle position
        if (paddle_x > 0 && paddle_y > 0 && paddle_x < screen_width - 1 && paddle_y < screen_height - 1) {
            paddle_x += paddle_v;
            printf("Paddle: %d, %d\n", paddle_x, paddle_y);
        }
        
        // Check if ball hits the paddle
        if (ball_x > paddle_x && ball_x < paddle_x + 10 && ball_y < paddle_y + 20) {
            ball_v *= -1;
            printf("Ball Hit Paddle!\n");
        }
        
        // Check if ball hits the bricks
        for (int y = 0; y < screen_height; y++) {
            for (int x = 0; x < screen_width; x++) {
                if (ball_x > x && ball_x < x + 10 && ball_y > y && ball_y < y + 10) {
                    score++;
                    printf("Score: %d\n", score);
                    ball_v *= -1;
                    printf("Ball Hit Brick!\n");
                }
            }
        }
        
        // Update paddle position
        if (ball_x > 0 && ball_x < screen_width - 1 && ball_y > 0 && ball_y < screen_height - 1) {
            printf("Ball: %d, %d\n", ball_x, ball_y);
        }
        
        // Update paddle position
        if (paddle_x > 0 && paddle_x < screen_width - 1 && paddle_y > 0 && paddle_y < screen_height - 1) {
            printf("Paddle: %d, %d\n", paddle_x, paddle_y);
        }
        
        printf("\n");
    }
    
    return 0;
}