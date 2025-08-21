//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define MAX_INVADERS 10

typedef struct {
    int x, y;
    int alive;
} Bullet;

typedef struct {
    int x, y;
} Invader;

void setup() {
    system("clear");
}

void drawBorders() {
    for (int i = 0; i < WIDTH; i++) {
        printf("#");
    }
    printf("\n");
}

void drawPlayer(int playerX) {
    printf("\033[%d;%dH", HEIGHT, playerX);
    printf("A");
}

void drawInvaders(Invader invaders[], int num) {
    for (int i = 0; i < num; i++) {
        if (invaders[i].y > 0) {
            printf("\033[%d;%dH", invaders[i].y, invaders[i].x);
            printf("V");
        }
    }
}

void drawBullet(Bullet bullet) {
    if (bullet.alive) {
        printf("\033[%d;%dH", bullet.y, bullet.x);
        printf("|");
    }
}

void eraseBullet(Bullet bullet) {
    if (bullet.alive) {
        printf("\033[%d;%dH", bullet.y, bullet.x);
        printf(" ");
    }
}

void moveInvaders(Invader invaders[], int num) {
    for (int i = 0; i < num; i++) {
        if (invaders[i].y < HEIGHT) {
            invaders[i].y++;
        }
    }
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

void clearScreen() {
    printf("\033[H\033[J");
}

int main() {
    int playerX = WIDTH / 2;
    Invader invaders[MAX_INVADERS];
    Bullet bullet = {0, 0, 0};
    int numInvaders = 5;

    // Initialize invaders
    srand(time(NULL));
    for (int i = 0; i < numInvaders; i++) {
        invaders[i].x = rand() % (WIDTH - 2) + 1;
        invaders[i].y = 1;
    }

    setup();
    while (1) {
        clearScreen();
        drawBorders();
        drawPlayer(playerX);
        drawInvaders(invaders, numInvaders);

        if (bullet.alive) {
            if (bullet.y > 0) {
                bullet.y--;
            } else {
                bullet.alive = 0;
            }
            drawBullet(bullet);
        }
        
        // Game Over condition
        for (int i = 0; i < numInvaders; i++) {
            if (invaders[i].y >= HEIGHT) {
                printf("\nGame Over! An invader has reached your base.\n");
                return 0;
            }
        }

        // User input for player movement and shooting
        int input = kbhit();
        if (input == 'a' && playerX > 1) {
            playerX--;
        } else if (input == 'd' && playerX < WIDTH - 2) {
            playerX++;
        } else if (input == ' ' && !bullet.alive) {
            bullet.x = playerX;
            bullet.y = HEIGHT - 1;
            bullet.alive = 1;
        }

        // Move invaders down the screen
        moveInvaders(invaders, numInvaders);

        usleep(100000); // Sleep for 100 milliseconds
    }

    return 0;
}