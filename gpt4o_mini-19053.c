//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define MAX_ENEMIES 10
#define SCREEN_WIDTH 20
#define SCREEN_HEIGHT 15

typedef struct {
    int x, y;
} Entity;

Entity player;
Entity enemies[MAX_ENEMIES];
int enemyCount = 0;
int gameRunning = 1;

void initGame() {
    player.x = SCREEN_WIDTH / 2;
    player.y = SCREEN_HEIGHT - 1;

    for (int i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].x = rand() % SCREEN_WIDTH;
        enemies[i].y = rand() % (SCREEN_HEIGHT / 2);
        enemyCount++;
    }
}

void draw() {
    printf("\033[H\033[J");  // Clear the screen
    for (int h = 0; h < SCREEN_HEIGHT; h++) {
        for (int w = 0; w < SCREEN_WIDTH; w++) {
            if (h == player.y && w == player.x) {
                printf("P");
            } else {
                int isEnemy = 0;
                for (int i = 0; i < enemyCount; i++) {
                    if (enemies[i].x == w && enemies[i].y == h) {
                        printf("E");
                        isEnemy = 1;
                        break;
                    }
                }
                if (!isEnemy) {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }
}

void movePlayer(int direction) {
    if (direction == -1 && player.x > 0) {
        player.x--;
    } else if (direction == 1 && player.x < SCREEN_WIDTH - 1) {
        player.x++;
    }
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

int getch(void) {
    int ch = getchar();
    return ch;
}

void updateEnemies() {
    for (int i = 0; i < enemyCount; i++) {
        enemies[i].y++;
        if (enemies[i].y >= SCREEN_HEIGHT) {
            enemies[i].x = rand() % SCREEN_WIDTH;
            enemies[i].y = rand() % (SCREEN_HEIGHT / 2);
        }
    }
}

void checkCollisions() {
    for (int i = 0; i < enemyCount; i++) {
        if (enemies[i].x == player.x && enemies[i].y == player.y) {
            gameRunning = 0;
        }
    }
}

int main() {
    initGame();

    while (gameRunning) {
        draw();
        if (kbhit()) {
            char ch = getch();
            if (ch == 'a') {  // Move left
                movePlayer(-1);
            } else if (ch == 'd') {  // Move right
                movePlayer(1);
            } else if (ch == 'q') {  // Quit game
                gameRunning = 0;
            }
        }
        updateEnemies();
        checkCollisions();
        usleep(200000);  // Game speed
    }

    printf("Game Over!\n");
    return 0;
}