//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 30
#define HEIGHT 20
#define NUM_ALIENS 10

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position pos;
    int isAlive;
} Alien;

typedef struct {
    Position pos;
    int isFiring;
} Player;

void clearScreen() {
    printf("\033[H\033[J");
}

void setCursorPosition(int x, int y) {
    printf("\033[%d;%dH", y, x);
}

void drawPlayer(Player *player) {
    setCursorPosition(player->pos.x, HEIGHT);
    printf("A");
}

void drawAliens(Alien aliens[], int numAliens) {
    for (int i = 0; i < numAliens; i++) {
        if (aliens[i].isAlive) {
            setCursorPosition(aliens[i].pos.x, aliens[i].pos.y);
            printf("X");
        }
    }
}

void drawBullet(Player *player, int *bulletY) {
    if (player->isFiring && *bulletY >= 0) {
        setCursorPosition(player->pos.x, *bulletY);
        printf("|");
    }
}

void updateBullet(int *bulletY) {
    if (*bulletY >= 0) (*bulletY)--;
}

void checkCollision(Alien aliens[], int numAliens, int bulletX, int bulletY) {
    for (int i = 0; i < numAliens; i++) {
        if (aliens[i].isAlive && aliens[i].pos.x == bulletX && aliens[i].pos.y == bulletY) {
            aliens[i].isAlive = 0;
            printf("\nAlien destroyed!\n");
        }
    }
}

int getKeyPress() {
    struct termios oldt, newt;
    int oldf;
    char ch;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if (ch != EOF) {
        return ch;
    }
    return -1;
}

void resetGame(Alien aliens[], Player *player, int *bulletY) {
    player->pos.x = WIDTH / 2;
    player->pos.y = HEIGHT;
    player->isFiring = 0;

    for (int i = 0; i < NUM_ALIENS; i++) {
        aliens[i].pos.x = i * 3 + 1; 
        aliens[i].pos.y = 1; 
        aliens[i].isAlive = 1;
    }
    
    *bulletY = -1; 
}

int main() {
    Player player;
    Alien aliens[NUM_ALIENS];
    int bulletY = -1;

    resetGame(aliens, &player, &bulletY);
    
    while (1) {
        clearScreen();
        drawPlayer(&player);
        drawAliens(aliens, NUM_ALIENS);
        drawBullet(&player, &bulletY);
        printf("Use LEFT (a), RIGHT (d) to move and SPACE to shoot. Press q to quit.\n");

        int key = getKeyPress();
        if (key == 'a' && player.pos.x > 1) {
            player.pos.x--;
        } else if (key == 'd' && player.pos.x < WIDTH - 1) {
            player.pos.x++;
        } else if (key == 32) { // spacebar
            if (!player.isFiring) {
                player.isFiring = 1;
                bulletY = HEIGHT - 1;
            }
        } else if (key == 'q') {
            break;
        }

        if (player.isFiring) {
            updateBullet(&bulletY);
            checkCollision(aliens, NUM_ALIENS, player.pos.x, bulletY);
            if (bulletY < 0) player.isFiring = 0;
        }
        
        usleep(100000); // Adjust for game speed
    }

    return 0;
}