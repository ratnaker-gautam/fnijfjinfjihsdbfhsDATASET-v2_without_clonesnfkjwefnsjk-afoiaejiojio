//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define BALL_SYMBOL 'O'
#define PADDLE_SYMBOL '#'

typedef struct {
    int x, y;
    int dirX, dirY;
} Ball;

typedef struct {
    int x, y; // The top position of the paddle
} Paddle;

void draw(Ball *ball, Paddle *playerPaddle, Paddle *aiPaddle);
void init(Ball *ball, Paddle *playerPaddle, Paddle *aiPaddle);
void updateBall(Ball *ball, Paddle *playerPaddle, Paddle *aiPaddle);
int kbhit(void);
void movePlayerPaddle(Paddle *paddle, int direction);
void moveAIPaddle(Paddle *aiPaddle, Ball *ball);
char getch(void);

int main(void) {
    Ball ball;
    Paddle playerPaddle, aiPaddle;
    init(&ball, &playerPaddle, &aiPaddle);
    
    while (1) {
        draw(&ball, &playerPaddle, &aiPaddle);
        updateBall(&ball, &playerPaddle, &aiPaddle);
        
        if (kbhit()) {
            char ch = getch();
            if (ch == 'w') {
                movePlayerPaddle(&playerPaddle, -1);
            } else if (ch == 's') {
                movePlayerPaddle(&playerPaddle, 1);
            } else if (ch == 'q') {
                break; // Quit the game
            }
        }
        
        moveAIPaddle(&aiPaddle, &ball);
        usleep(100000); // Sleep for 100ms
    }
    
    return 0;
}

void draw(Ball *ball, Paddle *playerPaddle, Paddle *aiPaddle) {
    system("clear"); // Clear the screen
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == ball->x && y == ball->y) {
                printf("%c", BALL_SYMBOL); // Draw ball
            } else if (x == 1 && (y >= playerPaddle->y && y < playerPaddle->y + PADDLE_HEIGHT)) {
                printf("%c", PADDLE_SYMBOL); // Draw player paddle
            } else if (x == WIDTH - 2 && (y >= aiPaddle->y && y < aiPaddle->y + PADDLE_HEIGHT)) {
                printf("%c", PADDLE_SYMBOL); // Draw AI paddle
            } else {
                printf(" "); // Empty space
            }
        }
        printf("\n");
    }
    printf("Controls: W (Up), S (Down), Q (Quit)\n");
}

void init(Ball *ball, Paddle *playerPaddle, Paddle *aiPaddle) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    ball->dirX = 1;
    ball->dirY = 1;
    
    playerPaddle->x = 1;
    playerPaddle->y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    
    aiPaddle->x = WIDTH - 2;
    aiPaddle->y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
}

void updateBall(Ball *ball, Paddle *playerPaddle, Paddle *aiPaddle) {
    ball->x += ball->dirX;
    ball->y += ball->dirY;
    
    // Collision with top and bottom
    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        ball->dirY = -ball->dirY; // Reverse direction
    }
    
    // Collision with paddles
    if (ball->x == playerPaddle->x + 1 && (ball->y >= playerPaddle->y && ball->y < playerPaddle->y + PADDLE_HEIGHT)) {
        ball->dirX = 1; // Bounce back
    }
    if (ball->x == aiPaddle->x - 1 && (ball->y >= aiPaddle->y && ball->y < aiPaddle->y + PADDLE_HEIGHT)) {
        ball->dirX = -1; // Bounce back
    }
    
    // Reset ball position if it goes out of bounds
    if (ball->x < 0 || ball->x > WIDTH) {
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
    }
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    
    if (read(STDIN_FILENO, &ch, 1) == 1) {
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        fcntl(STDIN_FILENO, F_SETFL, oldf);
        return 1;
    }
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    return 0;
}

void movePlayerPaddle(Paddle *paddle, int direction) {
    paddle->y += direction;
    // Keep the paddle within bounds
    if (paddle->y < 0) paddle->y = 0;
    if (paddle->y > HEIGHT - PADDLE_HEIGHT) paddle->y = HEIGHT - PADDLE_HEIGHT;
}

void moveAIPaddle(Paddle *aiPaddle, Ball *ball) {
    // Simple AI: Move towards the ball
    if (ball->y < aiPaddle->y) {
        aiPaddle->y--;
    } else if (ball->y >= aiPaddle->y + PADDLE_HEIGHT) {
        aiPaddle->y++;
    }
    // Keep the paddle within bounds
    if (aiPaddle->y < 0) aiPaddle->y = 0;
    if (aiPaddle->y > HEIGHT - PADDLE_HEIGHT) aiPaddle->y = HEIGHT - PADDLE_HEIGHT;
}

char getch(void) {
    char ch;
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}