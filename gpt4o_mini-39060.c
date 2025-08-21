//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 15
#define PLAYER 'W'
#define ALIEN 'A'
#define BULLET '^'

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
} Bullet;

Player player;
Bullet bullet;
int bullet_active = 0;
int score = 0;
int level = 1;

void init_game() {
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;
    bullet_active = 0;
    score = 0;
    level = 1;
}

void draw() {
    system("clear");
    printf("Score: %d   Level: %d\n", score, level);
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == player.y && j == player.x) {
                putchar(PLAYER);
            } else if (bullet_active && i == bullet.y && j == bullet.x) {
                putchar(BULLET);
            } else if (i < level && (j+level-1) % (level*3) == 0) {
                putchar(ALIEN);
            } else {
                putchar(' ');
            }
        }
        putchar('\n');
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

void shoot() {
    if (!bullet_active) {
        bullet.x = player.x;
        bullet.y = player.y - 1;
        bullet_active = 1;
    }
}

void update_bullet() {
    if (bullet_active) {
        bullet.y--;
        if (bullet.y < 0) {
            bullet_active = 0;
        }
    }
}

void check_collision() {
    if (bullet_active) {
        for (int i = 0; i < level; i++) {
            if (bullet.y == i && (bullet.x + level - 1) % (level * 3) == 0) {
                bullet_active = 0;
                score += 100;
                if (score % 500 == 0) {
                    level++;
                }
            }
        }
    }
}

int main() {
    init_game();

    while (1) {
        draw();
        
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a' && player.x > 0) {
                player.x--;
            } else if (ch == 'd' && player.x < WIDTH - 1) {
                player.x++;
            } else if (ch == ' ') {
                shoot();
            } else if (ch == 'q') {
                break;
            }
        }

        update_bullet();
        check_collision();
        usleep(100000);
    }

    printf("Game Over! Your Score: %d\n", score);
    return 0;
}