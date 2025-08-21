//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 30
#define HEIGHT 20
#define ALIEN_COUNT 5
#define BULLET_COUNT 3

typedef struct {
    int x, y;
    int alive;
} Alien;

typedef struct {
    int x, y;
    int active;
} Bullet;

typedef struct {
    int x, y;
} Player;

void setupAliens(Alien aliens[]) {
    for(int i = 0; i < ALIEN_COUNT; i++) {
        aliens[i].x = rand() % (WIDTH - 1);
        aliens[i].y = i;
        aliens[i].alive = 1;
    }
}

void setupBullet(Bullet bullets[]) {
    for(int i = 0; i < BULLET_COUNT; i++) {
        bullets[i].active = 0;
    }
}

void draw(Player player, Alien aliens[], Bullet bullets[]) {
    system("clear"); // For Linux terminal

    char screen[HEIGHT][WIDTH];

    // Initialize screen
    for(int i = 0; i < HEIGHT; i++)
        for(int j = 0; j < WIDTH; j++)
            screen[i][j] = ' ';

    // Draw player
    screen[player.y][player.x] = '^';

    // Draw aliens
    for(int i = 0; i < ALIEN_COUNT; i++) {
        if(aliens[i].alive) {
            screen[aliens[i].y][aliens[i].x] = 'A';
        }
    }

    // Draw bullets
    for(int i = 0; i < BULLET_COUNT; i++) {
        if(bullets[i].active) {
            screen[bullets[i].y][bullets[i].x] = '|';
        }
    }

    // Print screen
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            putchar(screen[i][j]);
        }
        putchar('\n');
    }
}

int getch() {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void moveAliens(Alien aliens[]) {
    for(int i = 0; i < ALIEN_COUNT; i++) {
        if(aliens[i].alive) {
            aliens[i].y += 1;
            if(aliens[i].y >= HEIGHT) {
                aliens[i].alive = 0; // Alien reaches bottom, considered dead
            }
        }
    }
}

void updateBullets(Bullet bullets[]) {
    for(int i = 0; i < BULLET_COUNT; i++) {
        if(bullets[i].active) {
            bullets[i].y -= 1; // Move bullet upwards
            if(bullets[i].y < 0) {
                bullets[i].active = 0; // Deactivate if out of bounds
            }
        }
    }
}

void checkCollisions(Alien aliens[], Bullet bullets[]) {
    for(int i = 0; i < BULLET_COUNT; i++) {
        if(bullets[i].active) {
            for(int j = 0; j < ALIEN_COUNT; j++) {
                if(aliens[j].alive && aliens[j].x == bullets[i].x && aliens[j].y == bullets[i].y) {
                    aliens[j].alive = 0; // Alien is hit
                    bullets[i].active = 0; // Bullet is used
                    break; // No need to check other aliens
                }
            }
        }
    }
}

int main() {
    Player player = {WIDTH / 2, HEIGHT - 1};
    Alien aliens[ALIEN_COUNT];
    Bullet bullets[BULLET_COUNT];

    setupAliens(aliens);
    setupBullet(bullets);

    while(1) {
        draw(player, aliens, bullets);

        // Control
        char ch = getch();
        if(ch == 'a' && player.x > 0) player.x--; // Move left
        if(ch == 'd' && player.x < WIDTH - 1) player.x++; // Move right
        if(ch == ' '){ // Shoot bullet
            for(int i = 0; i < BULLET_COUNT; i++) {
                if(!bullets[i].active) {
                    bullets[i].x = player.x;
                    bullets[i].y = player.y - 1;
                    bullets[i].active = 1;
                    break;
                }
            }
        }

        moveAliens(aliens);
        updateBullets(bullets);
        checkCollisions(aliens, bullets);

        usleep(200000); // Sleep for 200 ms
    }

    return 0;
}