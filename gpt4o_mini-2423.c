//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 15
#define MAX_ALIENS 10
#define ALIEN_CHAR 'A'
#define PLAYER_CHAR 'P'
#define BULLET_CHAR '|'
#define EMPTY_CHAR ' '

struct Alien {
    int x, y;
    int alive;
};

struct Player {
    int x, y;
};

char screen[HEIGHT][WIDTH];
struct Player player;
struct Alien aliens[MAX_ALIENS];

void initGame() {
    memset(screen, EMPTY_CHAR, sizeof(screen));
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;

    for (int i = 0; i < MAX_ALIENS; i++) {
        aliens[i].x = rand() % WIDTH;
        aliens[i].y = rand() % (HEIGHT / 2); // Aliens should start in the upper half
        aliens[i].alive = 1;
    }
}

void display() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(screen[i][j]);
        }
        putchar('\n');
    }
}

void draw() {
    memset(screen, EMPTY_CHAR, sizeof(screen));
    
    // Draw player
    screen[player.y][player.x] = PLAYER_CHAR;

    // Draw aliens
    for (int i = 0; i < MAX_ALIENS; i++) {
        if (aliens[i].alive) {
            screen[aliens[i].y][aliens[i].x] = ALIEN_CHAR;
        }
    }
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);
    int ch = getchar();
    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void movePlayer(int dir) {
    if (dir < 0 && player.x > 0) {
        player.x--;
    } else if (dir > 0 && player.x < WIDTH - 1) {
        player.x++;
    }
}

void shoot() {
    for (int i = HEIGHT - 2; i >= 0; i--) {
        if (screen[i][player.x] == BULLET_CHAR) {
            return; // Already shooting
        }
    }
    
    for (int i = HEIGHT - 2; i >= 0; i--) {
        if (screen[i][player.x] == EMPTY_CHAR) {
            screen[i][player.x] = BULLET_CHAR;
            break;
        }
    }
}

void updateBullets() {
    for (int i = HEIGHT - 2; i >= 0; i--) {
        for (int j = 0; j < WIDTH; j++) {
            if (screen[i][j] == BULLET_CHAR) {
                if (i == 0) {
                    screen[i][j] = EMPTY_CHAR; // Bullet goes off-screen
                } else {
                    screen[i][j] = EMPTY_CHAR;
                    screen[i - 1][j] = BULLET_CHAR; // Move bullet up
                }
            }
        }
    }
}

void checkCollision() {
    for (int i = 0; i < MAX_ALIENS; i++) {
        if (aliens[i].alive) {
            for (int j = 0; j < HEIGHT; j++) {
                if (screen[j][aliens[i].x] == BULLET_CHAR && j == aliens[i].y) {
                    aliens[i].alive = 0;
                    screen[j][aliens[i].x] = EMPTY_CHAR;
                    printf("Alien shot down!\n");
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    initGame();

    while (1) {
        draw();
        display();
        
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a') {
                movePlayer(-1);
            }
            if (ch == 'd') {
                movePlayer(1);
            }
            if (ch == ' ') {
                shoot();
            }
        }

        updateBullets();
        checkCollision();
        
        sleep(1);
    }

    return 0;
}