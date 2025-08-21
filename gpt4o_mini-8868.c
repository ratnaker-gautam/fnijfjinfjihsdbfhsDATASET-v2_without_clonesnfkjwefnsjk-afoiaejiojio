//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_ENEMIES 5

struct GameObject {
    int x, y;
    char symbol;
};

struct GameObject player;
struct GameObject enemies[NUM_ENEMIES];

int gameOver = 0;
int score = 0;

void setup() {
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;
    player.symbol = '^';

    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].x = i * 7 + 2;
        enemies[i].y = 1;
        enemies[i].symbol = '*';
    }
}

void clearScreen() {
    printf("\033[H\033[J");
}

void draw() {
    clearScreen();
    
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int isDrawn = 0;

            if (x == player.x && y == player.y) {
                printf("%c", player.symbol);
                isDrawn = 1;
            }

            for (int i = 0; i < NUM_ENEMIES; i++) {
                if (x == enemies[i].x && y == enemies[i].y) {
                    printf("%c", enemies[i].symbol);
                    isDrawn = 1;
                }
            }

            if (!isDrawn) {
                printf(" ");
            }
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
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

    int ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }

    return 0;
}

void update() {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (player.x == enemies[i].x && player.y == enemies[i].y) {
            gameOver = 1;
        }
    }
}

void input() {
    if (kbhit()) {
        char ch = getchar();
        if (ch == 'a' && player.x > 0) {
            player.x--;
        } else if (ch == 'd' && player.x < WIDTH - 1) {
            player.x++;
        } else if (ch == 'q') {
            gameOver = 1;
        }
    }
}

void enemyMovement() {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].y++;
        if (enemies[i].y >= HEIGHT) {
            enemies[i].y = 1; // Reset enemy position to the top
            enemies[i].x = rand() % (WIDTH - 2);
            score++;
        }
    }
}

int main() {
    setup();
    while (!gameOver) {
        draw();
        input();
        update();
        enemyMovement();
        usleep(100000); // Game speed
    }
    printf("Game Over! Final Score: %d\n", score);
    return 0;
}