//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define NALIENS 5

char screen[HEIGHT][WIDTH];
int playerX;
int score;

typedef struct {
    int x, y;
} Alien;

Alien aliens[NALIENS];

void initScreen() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = ' ';
        }
    }
}

void drawBorder() {
    for (int i = 0; i < WIDTH; i++) {
        screen[0][i] = '-';
        screen[HEIGHT-1][i] = '-';
    }
}

void drawPlayer() {
    screen[HEIGHT-2][playerX] = '^';
}

void drawAliens() {
    for (int i = 0; i < NALIENS; i++) {
        screen[aliens[i].y][aliens[i].x] = 'A';
    }
}

void clearScreen() {
    printf("\033[H\033[J");
}

void resetAliens() {
    for (int i = 0; i < NALIENS; i++) {
        aliens[i].x = rand() % (WIDTH - 2);
        aliens[i].y = 1 + (i % 3); // Spread aliens vertically
    }
}

void resetGame() {
    playerX = WIDTH / 2;
    score = 0;
    resetAliens();
}

int kbhit(void) {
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
    
    if(c != EOF){
        ungetc(c, stdin);
        return 1;
    }

    return 0;
}

void handleInput() {
    if (kbhit()) {
        char ch = getchar();
        if (ch == 'a' && playerX > 0)
            playerX--;
        else if (ch == 'd' && playerX < WIDTH - 1)
            playerX++;
        else if (ch == 'q') {
            printf("Quitting game...\n");
            exit(0);
        }
    }
}

void updateScreen() {
    clearScreen();
    initScreen();
    drawBorder();
    drawPlayer();
    drawAliens();

    // Display score
    printf("Score: %d\n", score);
    
    // Print screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(screen[i][j]);
        }
        putchar('\n');
    }
}

void gameLoop() {
    resetGame();
    
    while (1) {
        handleInput();
        updateScreen();
        usleep(200000); // Update every 200ms
    }
}

int main() {
    srand(time(NULL));
    gameLoop();
    return 0;
}