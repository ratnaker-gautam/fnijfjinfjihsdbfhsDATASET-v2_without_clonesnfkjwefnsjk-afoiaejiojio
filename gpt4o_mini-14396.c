//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define ALIEN '@'
#define SHIP '^'
#define BULLET '|'
#define EMPTY ' '

char screen[HEIGHT][WIDTH];
int shipPosition;
int score;
int gameRunning;

void initializeGame() {
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            screen[i][j] = EMPTY;

    shipPosition = WIDTH / 2;
    score = 0;
    gameRunning = 1;

    // Initialize aliens
    for (int i = 0; i < 5; i++)
        screen[2][i * 5 + 2] = ALIEN;
}

void drawScreen() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++)
            printf("%c", screen[i][j]);
        printf("\n");
    }
    printf("Score: %d\n", score);
}

int kbhit(void) {
    struct termios oldt, newt;
    int ch;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }

    return 0;
}

void moveShip(int direction) {
    if (direction == -1 && shipPosition > 0)
        shipPosition--;
    else if (direction == 1 && shipPosition < WIDTH - 1)
        shipPosition++;
}

void shoot(int bulletPosition) {
    for (int i = HEIGHT - 2; i >= 0; i--) {
        if (screen[i][bulletPosition] == ALIEN) {
            screen[i][bulletPosition] = EMPTY;
            score += 10;
            break;
        }
        if (screen[i][bulletPosition] == SHIP)
            continue;
        if (i == 0) {
            break;
        }
        screen[i][bulletPosition] = BULLET;
        screen[i + 1][bulletPosition] = EMPTY;
        drawScreen();
        usleep(30000);
        screen[i][bulletPosition] = EMPTY;
    }
}

void moveAliens() {
    static int direction = 1;
    static int descend = 0;

    for (int i = HEIGHT - 2; i >= 0; i--) {
        for (int j = 0; j < WIDTH; j++) {
            if (screen[i][j] == ALIEN) {
                screen[i][j] = EMPTY;
                if (j + direction >= 0 && j + direction < WIDTH)
                    screen[i][j + direction] = ALIEN;
                else {
                    direction *= -1;
                    screen[i + 1][j + direction] = ALIEN;
                    descend = 1;
                }
            }
        }
    }
    if (descend) {
        for (int i = HEIGHT - 2; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (screen[i][j] == ALIEN) {
                    gameRunning = 0;  // End game if alien reaches the ship
                }
            }
        }
    }
}

int main() {
    initializeGame();
    while (gameRunning) {
        drawScreen();
        moveAliens();
        if (kbhit()) {
            char ch = getchar();
            switch (ch) {
                case 'a':
                    moveShip(-1);
                    break;
                case 'd':
                    moveShip(1);
                    break;
                case ' ':
                    shoot(shipPosition);
                    break;
                case 'q':
                    gameRunning = 0;
                    break;
            }
        }
        usleep(50000);  // Adjust the speed of the game loop
    }
    printf("Game Over! Final Score: %d\n", score);
    return 0;
}