//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20

char board[HEIGHT][WIDTH];
int ballX, ballY, ballDX, ballDY;
int paddleY, aiPaddleY;
int scorePlayer = 0, scoreAI = 0;
int aiDifficulty = 1; // 1: Easy, 2: Medium, 3: Hard

void initialize() {
    srand(time(NULL));
    ballX = WIDTH / 2;
    ballY = HEIGHT / 2;
    ballDX = (rand() % 2) == 0 ? 1 : -1;  // Random initial direction
    ballDY = (rand() % 2) == 0 ? 1 : -1;  // Random initial direction
    paddleY = HEIGHT / 2 - 2;
    aiPaddleY = HEIGHT / 2 - 2;

    // Clear board
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = ' ';
        }
    }
}

void draw() {
    system("clear");
    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\n");
    for (int y = 0; y < HEIGHT; y++) {
        printf("#");
        for (int x = 0; x < WIDTH; x++) {
            if (x == ballX && y == ballY) {
                printf("O");
            } else if (x == 1 && (y >= paddleY && y <= paddleY + 4)) {
                printf("|");
            } else if (x == WIDTH - 2 && (y >= aiPaddleY && y <= aiPaddleY + 4)) {
                printf("|");
            } else {
                printf(" ");
            }
        }
        printf("#\n");
    }
    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\nScore: Player %d - AI %d\n", scorePlayer, scoreAI);
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    int c = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(c != EOF) {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

void updateAI() {
    // Simple AI logic based on difficulty level
    if (ballY > aiPaddleY + 2 && aiPaddleY + 4 < HEIGHT - 1) {
        aiPaddleY++;
    } else if (ballY < aiPaddleY + 2 && aiPaddleY > 0) {
        aiPaddleY--;
    }

    // Adjust behavior based on difficulty
    if (aiDifficulty == 2 && rand() % 2 == 0) { 
        // Occasional delay for medium difficulty
        usleep(50000);
    } else if (aiDifficulty == 3) { 
        // Fast reaction for hard difficulty
        aiPaddleY += (ballY - aiPaddleY - 2) / 5; // Predict ball position
    }
}

void update() {
    ballX += ballDX;
    ballY += ballDY;

    if (ballY >= HEIGHT || ballY <= 0) {
        ballDY = -ballDY; // Bounce off top/bottom walls
    }

    if (ballX == 1) {
        if (ballY >= paddleY && ballY <= paddleY + 4) {
            ballDX = -ballDX; // Hit by player's paddle
        } else {
            scoreAI++; // AI scores
            initialize(); // Reset the game
        }
    }

    if (ballX == WIDTH - 2) {
        if (ballY >= aiPaddleY && ballY <= aiPaddleY + 4) {
            ballDX = -ballDX; // Hit by AI's paddle
        } else {
            scorePlayer++; // Player scores
            initialize(); // Reset the game
        }
    }
}

void movePaddle() {
    if (kbhit()) {
        char ch = getchar();
        if (ch == 'w' && paddleY > 0) paddleY--;      // Move up
        if (ch == 's' && paddleY < HEIGHT - 5) paddleY++; // Move down
    }
}

int main() {
    initialize();
    while (1) {
        draw();
        movePaddle();
        updateAI();
        update();
        usleep(50000); // Control frame rate
    }
    return 0;
}