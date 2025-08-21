//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <signal.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define PADDLE_X (WIDTH - 2)
#define BALL_CHAR 'O'
#define PLAYER_PADDLE_CHAR '|'
#define AI_PADDLE_CHAR '|'
#define EMPTY ' '

int ballX, ballY, ballDirectionX, ballDirectionY;
int playerPaddleY, aiPaddleY;
int scorePlayer = 0, scoreAI = 0;

void setup();
void draw();
void input();
void logic();
void exit_game(int signum);
int kbhit();
char getch();
void move_ai();

int main() {
    signal(SIGINT, exit_game);
    setup();
    
    while (1) {
        draw();
        input();
        move_ai();
        logic();
        usleep(100000);
    }
    return 0;
}

void setup() {
    ballX = WIDTH / 2;
    ballY = HEIGHT / 2;
    ballDirectionX = 1;
    ballDirectionY = 1;
    playerPaddleY = (HEIGHT - PADDLE_HEIGHT) / 2;
    aiPaddleY = (HEIGHT - PADDLE_HEIGHT) / 2;
}

void exit_game(int signum) {
    printf("\nGame Over! Final Score - Player: %d | AI: %d\n", scorePlayer, scoreAI);
    exit(0);
}

void draw() {
    system("clear");
    for (int i = 0; i < WIDTH + 2; ++i) printf("#");
    printf("\n");

    for (int y = 0; y < HEIGHT; ++y) {
        printf("#");
        for (int x = 0; x < WIDTH; ++x) {
            if (x == ballX && y == ballY) {
                printf("%c", BALL_CHAR);
            }
            else if (x == PADDLE_X && y >= playerPaddleY && y < playerPaddleY + PADDLE_HEIGHT) {
                printf("%c", PLAYER_PADDLE_CHAR);
            }
            else if (x == 0 && y >= aiPaddleY && y < aiPaddleY + PADDLE_HEIGHT) {
                printf("%c", AI_PADDLE_CHAR);
            }
            else {
                printf("%c", EMPTY);
            }
        }
        printf("#\n");
    }

    for (int i = 0; i < WIDTH + 2; ++i) printf("#");
    printf("\nScore - Player: %d | AI: %d\n", scorePlayer, scoreAI);
}

void input() {
    if (kbhit()) {
        char current = getch();
        if (current == 'w' && playerPaddleY > 0) playerPaddleY--;
        if (current == 's' && playerPaddleY < HEIGHT - PADDLE_HEIGHT) playerPaddleY++;
        if (current == 'q') exit_game(0);
    }
}

void logic() {
    // Move the ball
    ballX += ballDirectionX;
    ballY += ballDirectionY;

    // Ball collision with paddles
    if (ballX == PADDLE_X && ballY >= playerPaddleY && ballY < playerPaddleY + PADDLE_HEIGHT) {
        ballDirectionX = -1;
        printf("Ding! The player paddled their way to victory!\n");
    }
    if (ballX == 0 && ballY >= aiPaddleY && ballY < aiPaddleY + PADDLE_HEIGHT) {
        ballDirectionX = 1;
        printf("Take that! AI got a paddle slap!\n");
    }

    // Ball collision with top or bottom
    if (ballY == 0 || ballY == HEIGHT - 1) {
        ballDirectionY = -ballDirectionY; // Bounce!
        printf("Boing! The ball is a trampoline!\n");
    }

    // Checking for scoring
    if (ballX >= WIDTH) {
        scoreAI++;
        ballX = WIDTH / 2;
        ballY = HEIGHT / 2;
        printf("AI scored! Time for some paddling exercises!\n");
    } else if (ballX < 0) {
        scorePlayer++;
        ballX = WIDTH / 2;
        ballY = HEIGHT / 2;
        printf("You scored! Time to celebrate with cake!\n");
    }
}

void move_ai() {
    if (ballY < aiPaddleY) {
        aiPaddleY--;
    } else if (ballY >= aiPaddleY + PADDLE_HEIGHT) {
        aiPaddleY++;
    }
}

int kbhit() {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

char getch() {
    return getchar();
}