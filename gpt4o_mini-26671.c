//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 30
#define HEIGHT 10
#define OBSTACLE_CHAR 'X'
#define DINO_CHAR 'D'
#define EMPTY_CHAR ' '

char screen[HEIGHT][WIDTH];
int dinoPosition = HEIGHT / 2;
int score = 0;
int obstaclePosition = WIDTH - 1;

void clearScreen() {
    printf("\033[H\033[J");
}

void initScreen() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = EMPTY_CHAR;
        }
    }
}

void placeDino() {
    screen[dinoPosition][1] = DINO_CHAR;
}

void placeObstacle() {
    if (obstaclePosition < WIDTH) {
        screen[dinoPosition][obstaclePosition] = OBSTACLE_CHAR;
    }
}

void moveObstacle() {
    if (obstaclePosition > 0) {
        obstaclePosition--;
    } else {
        score++;
        obstaclePosition = WIDTH - 1;
    }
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

void jump() {
    if (dinoPosition > 0) {
        screen[dinoPosition][1] = EMPTY_CHAR;
        dinoPosition--;
        screen[dinoPosition][1] = DINO_CHAR;
    }
}

void slide() {
    if (dinoPosition < HEIGHT - 1) {
        screen[dinoPosition][1] = EMPTY_CHAR;
        dinoPosition++;
        screen[dinoPosition][1] = DINO_CHAR;
    }
}

int checkCollision() {
    return screen[dinoPosition][obstaclePosition] == OBSTACLE_CHAR;
}

void displayScore() {
    printf("Score: %d\n", score);
}

int main() {
    char command;

    initScreen();
    placeDino();

    while (1) {
        clearScreen();

        // Move obstacle
        moveObstacle();
        
        // Place obstacle
        placeObstacle();

        // Check for collision
        if (checkCollision()) {
            printf("Game Over! Final Score: %d\n", score);
            break;
        }

        // Display the game state
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                printf("%c", screen[i][j]);
            }
            printf("\n");
        }

        displayScore();

        // Clear the previous dino position
        screen[dinoPosition][1] = EMPTY_CHAR;

        // Check for player input
        if (kbhit()) {
            command = getchar();
            if (command == 'j') {
                jump();
            } else if (command == 's') {
                slide();
            }
        }

        // Reset the dino position for display
        screen[dinoPosition][1] = DINO_CHAR;

        // Control the game speed
        usleep(200000); // 200 ms
    }

    return 0;
}