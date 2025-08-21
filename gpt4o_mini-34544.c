//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 15
#define INVADERS 5
#define BULLET '*'
#define SHIP '^'
#define EMPTY ' '

char screen[HEIGHT][WIDTH];
int ship_position;
int invader_positions[INVADERS];
int bullet_position = -1; 
int score = 0;

void initializeGame() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = EMPTY;
        }
    }
    ship_position = WIDTH / 2;
    for (int i = 0; i < INVADERS; i++) {
        invader_positions[i] = rand() % (WIDTH - 1);
    }
}

void drawScreen() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == HEIGHT - 1 && j == ship_position) {
                printf("%c", SHIP);
            } else if (i == bullet_position && j == ship_position) {
                printf("%c", BULLET);
            } else {
                int is_invader = 0;
                for (int k = 0; k < INVADERS; k++) {
                    if (i == k && j == invader_positions[k]) {
                        printf("V");
                        is_invader = 1;
                        break;
                    }
                }
                if (!is_invader) {
                    printf("%c", screen[i][j]);
                }
            }
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

int kbhit(void) {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch != EOF ? ch : -1;
}

void moveShip(int direction) {
    if (direction == 1 && ship_position < WIDTH - 1) { // Right
        ship_position++;
    } else if (direction == -1 && ship_position > 0) { // Left
        ship_position--;
    }
}

void shoot() {
    if (bullet_position == -1) {
        bullet_position = HEIGHT - 2;
    }
}

void updateBullet() {
    if (bullet_position > 0) {
        bullet_position--;
    } else {
        bullet_position = -1; // Reset bullet when it goes off screen
    }
}

void updateInvaders() {
    for (int k = 0; k < INVADERS; k++) {
        if (rand() % 10 < 2) { // Randomly make invaders move down
            if (k < HEIGHT - 1) {
                invader_positions[k]++;
            } else {
                printf("GAME OVER! Invaders reached the bottom.\n");
                exit(0);
            }
        }
    }
}

void checkCollision() {
    for (int k = 0; k < INVADERS; k++) {
        if (bullet_position == k && invader_positions[k] == ship_position) {
            score++;
            bullet_position = -1; // Reset bullet on hit
            invader_positions[k] = WIDTH + 1; // Remove invader
            printf("Hit! Score: %d\n", score);
        }
    }
}

int main() {
    srand(time(NULL));
    initializeGame();
    
    while (1) {
        drawScreen();
        updateBullet();
        updateInvaders();
        checkCollision();

        if (kbhit() == 'a') {
            moveShip(-1); // move left
        } else if (kbhit() == 'd') {
            moveShip(1); // move right
        } else if (kbhit() == ' ') {
            shoot(); // shoot bullet
        }
        
        usleep(200000); // Sleep for 0.2 seconds
    }
    return 0;
}