//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_COUNT 35
#define BALL_SPEED 1

// Define the ball structure
typedef struct {
    int x, y;
    int dx, dy; // Movement vectors
} Ball;

// Define the paddle structure
typedef struct {
    int x;
} Paddle;

// Define a brick structure
typedef struct {
    int x, y;
    int destroyed;
} Brick;

// Function prototypes
void initBricks(Brick bricks[], int count);
void drawGame(Ball ball, Paddle paddle, Brick bricks[], int count);
void moveBall(Ball *ball, Paddle paddle, Brick bricks[], int count);
int keyPressed();
char getch();

int main() {
    Ball ball = {WIDTH / 2, HEIGHT / 2, BALL_SPEED, BALL_SPEED};
    Paddle paddle = {WIDTH / 2 - PADDLE_WIDTH / 2};
    Brick bricks[BRICK_COUNT];
    int gameRunning = 1;
    
    initBricks(bricks, BRICK_COUNT);
    
    // Game loop
    while (gameRunning) {
        if (keyPressed()) {
            char ch = getch();
            if (ch == 'q') gameRunning = 0; // Quit the game
            if (ch == 'a' && paddle.x > 0) paddle.x -= 2; // Move left
            if (ch == 'd' && paddle.x < WIDTH - PADDLE_WIDTH) paddle.x += 2; // Move right
        }
        
        moveBall(&ball, paddle, bricks, BRICK_COUNT);
        drawGame(ball, paddle, bricks, BRICK_COUNT);
        usleep(100000); // Control the speed of the game
    }
    
    return 0;
}

void initBricks(Brick bricks[], int count) {
    int index = 0;
    for (int row = 0; row < 5; row++) {
        for (int col = 0; col < 7; col++) {
            bricks[index].x = col * (WIDTH / 7) + 1;
            bricks[index].y = row + 1;
            bricks[index].destroyed = 0;
            index++;
        }
    }
}

void drawGame(Ball ball, Paddle paddle, Brick bricks[], int count) {
    // Clear the screen
    printf("\033[H\033[J");
    
    // Draw the walls
    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\n");
    
    // Draw the play area
    for (int y = 0; y < HEIGHT; y++) {
        printf("#");
        for (int x = 0; x < WIDTH; x++) {
            int printed = 0;
            
            // Draw the ball
            if (x == ball.x && y == ball.y) {
                printf("O");
                printed = 1;
            }
            
            // Draw the paddle
            if (y == HEIGHT - 1 && x >= paddle.x && x < paddle.x + PADDLE_WIDTH) {
                printf("=");
                printed = 1;
            }
            
            // Draw bricks
            for (int i = 0; i < count; i++) {
                if (!bricks[i].destroyed && x >= bricks[i].x && x < bricks[i].x + (WIDTH / 7) && y == bricks[i].y) {
                    printf("#");
                    printed = 1;
                }
            }
            
            if (!printed) printf(" ");
        }
        printf("#\n");
    }
    
    // Draw the bottom wall
    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\n");
}

void moveBall(Ball *ball, Paddle paddle, Brick bricks[], int count) {
    // Move the ball
    ball->x += ball->dx;
    ball->y += ball->dy;

    // Ball collision with walls
    if (ball->x <= 0 || ball->x >= WIDTH - 1) ball->dx = -ball->dx; // Change direction on the vertical walls
    if (ball->y <= 0) ball->dy = -ball->dy; // Change direction on the top wall
    
    // Ball collision with paddle
    if (ball->y == HEIGHT - 1 && ball->x >= paddle.x && ball->x < paddle.x + PADDLE_WIDTH) {
        ball->dy = -ball->dy;
    }
    
    // Ball collision with bricks
    for (int i = 0; i < count; i++) {
        if (!bricks[i].destroyed &&
            ball->x >= bricks[i].x && ball->x < bricks[i].x + (WIDTH / 7) &&
            ball->y == bricks[i].y) {
            ball->dy = -ball->dy; // Reverse ball direction
            bricks[i].destroyed = 1; // Mark brick as destroyed
        }
    }
}

int keyPressed() {
    struct termios oldt, newt;
    int oldf;

    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);

    int ch = getchar();

    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);

    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

char getch() {
    return getchar();
}