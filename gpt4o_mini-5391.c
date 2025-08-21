//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20
#define ENEMY_COUNT 5
#define BULLET_COUNT 5

typedef struct {
    int x;
    int y;
    int alive;
} Player;

typedef struct {
    int x;
    int y;
    int alive;
} Enemy;

typedef struct {
    int x;
    int y;
    int alive;
} Bullet;

Player player;
Enemy enemies[ENEMY_COUNT];
Bullet bullets[BULLET_COUNT];

void setup() {
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;
    player.alive = 1;

    for (int i = 0; i < ENEMY_COUNT; i++) {
        enemies[i].x = i * (WIDTH / ENEMY_COUNT);
        enemies[i].y = 1; 
        enemies[i].alive = 1;
    }

    for (int i = 0; i < BULLET_COUNT; i++) {
        bullets[i].alive = 0; 
    }
}

void draw() {
    system("clear");
    char screen[HEIGHT][WIDTH + 1];
    memset(screen, ' ', sizeof(screen));
    
    for (int i = 0; i < HEIGHT; i++) {
        screen[i][WIDTH] = '\0';
    }

    // Draw Player
    if (player.alive) {
        screen[player.y][player.x] = '^';
    }

    // Draw Enemies
    for (int i = 0; i < ENEMY_COUNT; i++) {
        if (enemies[i].alive) {
            screen[enemies[i].y][enemies[i].x] = 'E';
        }
    }

    // Draw Bullets
    for (int i = 0; i < BULLET_COUNT; i++) {
        if (bullets[i].alive) {
            screen[bullets[i].y][bullets[i].x] = '|';
        }
    }

    // Print the screen
    for (int i = 0; i < HEIGHT; i++) {
        printf("%s\n", screen[i]);
    }
}

int kbhit() {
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

void input() {
    if (kbhit()) {
        char c = getchar();
        switch (c) {
            case 'a':
                if (player.x > 0) player.x--;
                break;
            case 'd':
                if (player.x < WIDTH - 1) player.x++;
                break;
            case ' ':
                for (int i = 0; i < BULLET_COUNT; i++) {
                    if (!bullets[i].alive) {
                        bullets[i].x = player.x;
                        bullets[i].y = player.y - 1;
                        bullets[i].alive = 1;
                        break;
                    }
                }
                break;
            case 'q':
                player.alive = 0; // Exit game
                break;
        }
    }
}

void update() {
    // Move bullets
    for (int i = 0; i < BULLET_COUNT; i++) {
        if (bullets[i].alive) {
            bullets[i].y--;
            if (bullets[i].y < 0) {
                bullets[i].alive = 0;
            }
        }
    }

    // Check for bullet collision with enemies
    for (int i = 0; i < BULLET_COUNT; i++) {
        if (bullets[i].alive) {
            for (int j = 0; j < ENEMY_COUNT; j++) {
                if (enemies[j].alive && bullets[i].x == enemies[j].x && bullets[i].y == enemies[j].y) {
                    enemies[j].alive = 0;
                    bullets[i].alive = 0;
                }
            }
        }
    }

    // Move enemies down
    for (int i = 0; i < ENEMY_COUNT; i++) {
        if (enemies[i].alive) {
            enemies[i].y++;
            if (enemies[i].y >= HEIGHT) {
                player.alive = 0; // Game over
            }
        }
    }
}

int main() {
    setup();
    while (player.alive) {
        draw();
        input();
        update();
        usleep(100000); // Delay to control frame rate
    }
    printf("Game Over!\n");
    return 0;
}