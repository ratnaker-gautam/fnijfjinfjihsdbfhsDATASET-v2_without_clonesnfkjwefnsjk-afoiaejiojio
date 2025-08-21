//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_ENEMIES 5
#define INITIAL_LIFE 3

// Structure for Game Objects
typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
} Enemy;

Player player;
Enemy enemies[NUM_ENEMIES];
int bullet_x, bullet_y;
int score = 0;
int lives;

void initGame() {
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;
    bullet_x = -1;
    bullet_y = -1;

    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].x = i * (WIDTH / NUM_ENEMIES);
        enemies[i].y = 0;
    }

    lives = INITIAL_LIFE;
}

void draw() {
    system("clear");
    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\n");
    
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == player.y && j == player.x) {
                printf("A"); // Player
            } else if (bullet_y == i && bullet_x == j) {
                printf("|"); // Bullet
            } else {
                int enemy_found = 0;
                for (int k = 0; k < NUM_ENEMIES; k++) {
                    if (enemies[k].y == i && enemies[k].x == j) {
                        printf("V"); // Enemy
                        enemy_found = 1;
                        break;
                    }
                }
                if (!enemy_found) {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }
    
    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\nScore: %d  Lives: %d\n", score, lives);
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

void getInput() {
    if (kbhit()) {
        char c = getchar();
        if (c == 'a' && player.x > 0) {
            player.x--;
        } else if (c == 'd' && player.x < WIDTH - 1) {
            player.x++;
        } else if (c == ' ') {
            if (bullet_y == -1) {
                bullet_x = player.x;
                bullet_y = player.y - 1;
            }
        }
    }
}

void update() {
    if (bullet_y >= 0) {
        bullet_y--;
        if (bullet_y < 0) {
            bullet_x = -1;
            bullet_y = -1;
        }

        for (int i = 0; i < NUM_ENEMIES; i++) {
            if (enemies[i].x == bullet_x && enemies[i].y == bullet_y) {
                score += 10;
                bullet_x = -1;
                bullet_y = -1;
                enemies[i].x = -1;  // Remove this enemy
                enemies[i].y = -1;  // Mark it as dead
                break;
            }
        }
    }

    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (enemies[i].y >= HEIGHT) {
            lives--;
            enemies[i].y = 0;  // Reset enemy
            enemies[i].x = rand() % WIDTH; // Random position
            if (lives <= 0) {
                printf("Game Over! Final Score: %d\n", score);
                exit(0);
            }
        } else if (enemies[i].x != -1) {
            enemies[i].y++; // Move enemies down
        }
    }
}

int main() {
    initGame();
    while (1) {
        draw();
        getInput();
        update();
        usleep(100000); // Control game speed
    }
    return 0;
}