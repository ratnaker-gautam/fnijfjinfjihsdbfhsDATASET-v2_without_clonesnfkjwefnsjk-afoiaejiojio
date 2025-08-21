//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <signal.h>

#define WIDTH 40
#define HEIGHT 20
#define INVADER_CHAR 'V'
#define SPACESHIP_CHAR '^'
#define BULLET_CHAR '|'

char screen[HEIGHT][WIDTH];
int spaceshipPosition = WIDTH / 2;
int invaderPositions[5] = {10, 12, 14, 16, 18};
int bulletY = -1, bulletX = -1;

void initScreen() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            screen[y][x] = ' ';
        }
    }
}

void drawScreen() {
    printf("\033[H\033[J"); // Clear screen
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(screen[y][x]);
        }
        putchar('\n');
    }
    fflush(stdout);
}

void setInvaders() {
    for (int i = 0; i < 5; i++) {
        if (invaderPositions[i] < HEIGHT)
            screen[invaderPositions[i]][i*5] = INVADER_CHAR;
    }
}

void setSpaceship() {
    screen[HEIGHT - 1][spaceshipPosition] = SPACESHIP_CHAR;
}

void setBullet() {
    if (bulletY >= 0) {
        screen[bulletY][bulletX] = BULLET_CHAR;
    }
}

void clearBullet() {
    if (bulletY >= 0) {
        screen[bulletY][bulletX] = ' ';
    }
}

void updateBullet() {
    if (bulletY > 0) {
        clearBullet();
        bulletY--;
    }
}

int kbhit() {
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

void handleInput() {
    if (kbhit()) {
        char ch = getchar();
        if (ch == 'a' || ch == 'A') {
            if (spaceshipPosition > 0) {
                screen[HEIGHT - 1][spaceshipPosition] = ' ';
                spaceshipPosition--;
            }
        }
        else if (ch == 'd' || ch == 'D') {
            if (spaceshipPosition < WIDTH - 1) {
                screen[HEIGHT - 1][spaceshipPosition] = ' ';
                spaceshipPosition++;
            }
        }
        else if (ch == ' ') {
            if (bulletY <= 0) {
                bulletX = spaceshipPosition;
                bulletY = HEIGHT - 2;
            }
        }
        else if (ch == 'q' || ch == 'Q') {
            exit(0);
        }
    }
}

void updateInvaders() {
    for (int i = 0; i < 5; i++) {
        invaderPositions[i]++;
    }
}

void checkHit() {
    if (bulletY >= 0) {
        for (int i = 0; i < 5; i++) {
            if (bulletX == i * 5 && bulletY == invaderPositions[i]) {
                invaderPositions[i] = HEIGHT; // Remove the invader
                bulletY = -1; // Reset bullet
            }
        }
    }
}

int main() {
    initScreen();
    while (1) {
        initScreen();
        setInvaders();
        setSpaceship();
        setBullet();
        updateBullet();
        checkHit();
        updateInvaders();
        handleInput();
        drawScreen();
        usleep(100000); // Adjust the speed of the game
    }
    return 0;
}