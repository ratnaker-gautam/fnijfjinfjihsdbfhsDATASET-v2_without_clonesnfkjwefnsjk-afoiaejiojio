//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 1
#define BALL_SYMBOL 'O'
#define PADDLE_SYMBOL '|'
#define EMPTY_SPACE ' '

char field[HEIGHT][WIDTH];
int ball_x, ball_y, ball_dx, ball_dy;
int player_paddle_y, ai_paddle_y;

void initializeGame() {
    // Initialize field
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            field[i][j] = EMPTY_SPACE;
        }
    }

    // Initialize ball position and direction
    ball_x = WIDTH / 2;
    ball_y = HEIGHT / 2;
    ball_dx = (rand() % 2) == 0 ? -1 : 1; // Random direction
    ball_dy = (rand() % 2) == 0 ? -1 : 1; // Random direction

    // Initialize paddles
    player_paddle_y = HEIGHT / 2;
    ai_paddle_y = HEIGHT / 2;
}

void drawField() {
    // Clear the terminal
    printf("\033[H\033[J");
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            if (i == player_paddle_y) {
                field[i][0] = PADDLE_SYMBOL; // Player's paddle
            } else {
                field[i][0] = EMPTY_SPACE;
            }

            if (i == ai_paddle_y) {
                field[i][WIDTH - 1] = PADDLE_SYMBOL; // AI's paddle
            } else {
                field[i][WIDTH - 1] = EMPTY_SPACE;
            }

            if (i == ball_y && j == ball_x) {
                putchar(BALL_SYMBOL); // Ball
            } else {
                putchar(field[i][j]);
            }
        }
        putchar('\n');
    }
    fflush(stdout);
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int res;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    res = read(STDIN_FILENO, &ch, 1);
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if(res == 1) {
        return ch;
    }

    return 0;
}

void updateBall() {
    // Update ball position
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Ball collision with top/bottom
    if(ball_y <= 0 || ball_y >= HEIGHT - 1) {
        ball_dy *= -1;
    }

    // Ball collision with paddles
    if(ball_x <= 1) {
        if(ball_y == player_paddle_y) {
            ball_dx *= -1; // Reflect ball
        } else {
            printf("AI wins!\n");
            exit(0);
        }
    }
    if(ball_x >= WIDTH - 2) {
        if(ball_y == ai_paddle_y) {
            ball_dx *= -1; // Reflect ball
        } else {
            printf("Player wins!\n");
            exit(0);
        }
    }
}

void updateAIPaddle() {
    // Simple AI logic
    if(ball_y < ai_paddle_y && ai_paddle_y > 0) {
        ai_paddle_y--;
    } else if(ball_y > ai_paddle_y && ai_paddle_y < HEIGHT - 1) {
        ai_paddle_y++;
    }
}

int main() {
    srand(time(NULL));
    initializeGame();

    while(1) {
        drawField();
        
        // Player input
        int ch = kbhit();
        if(ch == 'w' && player_paddle_y > 0) player_paddle_y--;
        else if(ch == 's' && player_paddle_y < HEIGHT - 1) player_paddle_y++;

        updateAIPaddle();
        updateBall();

        usleep(100000); // Frame rate control
    }

    return 0;
}