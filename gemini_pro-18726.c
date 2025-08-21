//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#define WIDTH 80
#define HEIGHT 25

//Sherlock Holmes theme
char *sherlock = "Elementary, my dear Watson!";

//Game board
char board[HEIGHT][WIDTH];

//Paddle
int paddle_x, paddle_y;

//Ball
float ball_x, ball_y;
float ball_dx, ball_dy;

//Bricks
int bricks[HEIGHT][WIDTH];

//Score
int score;

//Lives
int lives;

//Game loop flag
int running;

//Function to initialize the game
void init_game() {
    //Clear the board
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = ' ';
        }
    }

    //Set the paddle
    paddle_x = WIDTH / 2;
    paddle_y = HEIGHT - 2;

    //Set the ball
    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 4;
    ball_dx = -1.0f;
    ball_dy = -1.0f;

    //Set the bricks
    for (int i = 0; i < HEIGHT - 4; i++) {
        for (int j = 0; j < WIDTH; j++) {
            bricks[i][j] = 1;
        }
    }

    //Set the score
    score = 0;

    //Set the lives
    lives = 3;

    //Set the game loop flag
    running = 1;
}

//Function to draw the game
void draw_game() {
    //Clear the screen
    system("clear");

    //Draw the board
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }

    //Draw the paddle
    for (int i = 0; i < 5; i++) {
        board[paddle_y][paddle_x + i] = '=';
    }

    //Draw the ball
    board[(int)ball_y][(int)ball_x] = 'O';

    //Draw the bricks
    for (int i = 0; i < HEIGHT - 4; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (bricks[i][j]) {
                board[i][j] = '#';
            }
        }
    }

    //Draw the score
    printf("Score: %d\n", score);

    //Draw the lives
    printf("Lives: %d\n", lives);
}

//Function to update the game
void update_game() {
    //Update the ball's position
    ball_x += ball_dx;
    ball_y += ball_dy;

    //Check if the ball has hit a wall
    if (ball_x < 0 || ball_x > WIDTH - 1) {
        ball_dx *= -1;
    }
    if (ball_y < 0) {
        ball_dy *= -1;
    } else if (ball_y > HEIGHT - 1) {
        lives--;
        if (lives == 0) {
            running = 0;
        } else {
            init_game();
        }
    }

    //Check if the ball has hit the paddle
    if (ball_y == paddle_y && ball_x >= paddle_x && ball_x < paddle_x + 5) {
        ball_dy *= -1;
        float dx = ball_x - (paddle_x + 2.5f);
        ball_dx = dx / 2.5f;
    }

    //Check if the ball has hit a brick
    for (int i = 0; i < HEIGHT - 4; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (bricks[i][j] &&
                ball_x >= j && ball_x < j + 1 &&
                ball_y >= i && ball_y < i + 1) {
                bricks[i][j] = 0;
                score++;
                ball_dy *= -1;
            }
        }
    }

    //Check if the player has won
    int bricks_remaining = 0;
    for (int i = 0; i < HEIGHT - 4; i++) {
        for (int j = 0; j < WIDTH; j++) {
            bricks_remaining += bricks[i][j];
        }
    }
    if (bricks_remaining == 0) {
        running = 0;
        printf("%s\n", sherlock);
    }
}

//Function to handle keyboard input
void handle_input() {
    char key = getchar();
    if (key == 'a' && paddle_x > 0) {
        paddle_x--;
    } else if (key == 'd' && paddle_x < WIDTH - 5) {
        paddle_x++;
    } else if (key == 'q') {
        running = 0;
    }
}

//Main function
int main() {
    //Seed the random number generator
    srand(time(NULL));

    //Initialize the game
    init_game();

    //Game loop
    while (running) {
        //Draw the game
        draw_game();

        //Update the game
        update_game();

        //Handle keyboard input
        handle_input();
    }

    //Game over
    printf("Game over!\n");
    printf("Score: %d\n", score);
    return 0;
}