//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>

#define WIDTH 30
#define HEIGHT 10
#define NUM_ENEMIES 5
#define BULLET_LIMIT 5
#define ENEMY_CHAR 'E'
#define PLAYER_CHAR 'A'
#define BULLET_CHAR '|'

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
} Bullet;

Player player;
Bullet bullets[BULLET_LIMIT];
int bullet_count = 0;
int enemies[NUM_ENEMIES][2]; // Enemies' positions

void setup() {
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;

    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i][0] = rand() % WIDTH;  // Enemy x coordinate
        enemies[i][1] = i;                // Enemy y coordinate
    }
}

void draw() {
    system("clear");
    
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == player.y && x == player.x) {
                printf("%c", PLAYER_CHAR);
            } else {
                int is_enemy = 0;
                for (int i = 0; i < NUM_ENEMIES; i++) {
                    if (enemies[i][0] == x && enemies[i][1] == y) {
                        printf("%c", ENEMY_CHAR);
                        is_enemy = 1;
                        break;
                    }
                }
                if (is_enemy == 0) {
                    int is_bullet = 0;
                    for (int j = 0; j < bullet_count; j++) {
                        if (bullets[j].x == x && bullets[j].y == y) {
                            printf("%c", BULLET_CHAR);
                            is_bullet = 1;
                            break;
                        }
                    }
                    if (!is_bullet) {
                        printf(" ");
                    }
                }
            }
        }
        printf("\n");
    }
}

void shoot() {
    if (bullet_count < BULLET_LIMIT) {
        bullets[bullet_count].x = player.x;
        bullets[bullet_count].y = player.y - 1; // Start just above the player
        bullet_count++;
    }
}

void update_bullets() {
    for (int i = 0; i < bullet_count; i++) {
        bullets[i].y--;

        // Check for bullet collision with enemies
        for (int j = 0; j < NUM_ENEMIES; j++) {
            if (bullets[i].x == enemies[j][0] && bullets[i].y == enemies[j][1]) {
                enemies[j][0] = -1; // Mark enemy as hit
                enemies[j][1] = -1; // Invalidate enemy's position
                bullets[i] = bullets[bullet_count - 1]; // Replace hit bullet with last bullet
                bullet_count--;
                break;
            }
        }
    }
}

void update_enemies() {
    // Simple movement of enemies downwards
    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (enemies[i][1] != -1) {
            enemies[i][1]++;
            if (enemies[i][1] >= HEIGHT) {
                printf("Game Over! An enemy reached the bottom!\n");
                exit(0);
            }
        }
    }
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char buff[1];

    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);

    int result;
    if (read(0, buff, 1) > 0) {
        result = buff[0];
    } else {
        result = 0;
    }

    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);
    return result;
}

int main() {
    setup();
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
            }
        }
        update_bullets();
        update_enemies();
        usleep(100000); // Slow down the loop
    }
    return 0;
}