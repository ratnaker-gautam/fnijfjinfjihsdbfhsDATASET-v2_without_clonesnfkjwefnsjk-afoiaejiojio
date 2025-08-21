//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define MAX_ALIENS 6
#define BULLET '*'
#define ALIEN 'A'
#define PLAYER 'P'
#define EMPTY ' '

struct Player {
    int x;
};

struct Bullet {
    int x;
    int y;
};

struct Alien {
    int x;
    int y;
};

void clearScreen() {
    printf("\033[H\033[J");
}

void drawBorder() {
    for(int i = 0; i < WIDTH; i++) {
        putchar('#');
    }
    putchar('\n');
}

void drawScene(struct Player player, struct Alien aliens[], struct Bullet bullet) {
    clearScreen();
    drawBorder();
    
    for (int h = 0; h < HEIGHT; h++) {
        for (int w = 0; w < WIDTH; w++) {
            if (h == HEIGHT - 1 && w == player.x) {
                putchar(PLAYER);
            } else if (bullet.y == h && bullet.x == w) {
                putchar(BULLET);
            } else {
                int alienPresent = 0;
                for (int a = 0; a < MAX_ALIENS; a++) {
                    if (aliens[a].y == h && aliens[a].x == w) {
                        putchar(ALIEN);
                        alienPresent = 1;
                        break;
                    }
                }
                if (!alienPresent) putchar(EMPTY);
            }
        }
        putchar('\n');
    }
    
    drawBorder();
}

int kbhit(void) {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

int main() {
    struct Player player = { .x = WIDTH / 2 };
    struct Bullet bullet = { .x = -1, .y = -1 };
    struct Alien aliens[MAX_ALIENS];
    
    srand(time(0));
    for (int i = 0; i < MAX_ALIENS; i++) {
        aliens[i].x = rand() % WIDTH;
        aliens[i].y = rand() % (HEIGHT - 1);
    }

    while (1) {
        drawScene(player, aliens, bullet);
        
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a' && player.x > 0) player.x--;
            if (ch == 'd' && player.x < WIDTH - 1) player.x++;
            if (ch == ' ') {
                bullet.x = player.x;
                bullet.y = HEIGHT - 2;
            }
        }
        
        if (bullet.y > 0) {
            bullet.y--;
            for (int a = 0; a < MAX_ALIENS; a++) {
                if (aliens[a].x == bullet.x && aliens[a].y == bullet.y) {
                    aliens[a].x = -1; // mark alien as destroyed
                    aliens[a].y = -1;
                    bullet.x = -1;    // remove bullet
                    bullet.y = -1;
                }
            }
        }
        
        usleep(300000);
    }
    
    return 0;
}