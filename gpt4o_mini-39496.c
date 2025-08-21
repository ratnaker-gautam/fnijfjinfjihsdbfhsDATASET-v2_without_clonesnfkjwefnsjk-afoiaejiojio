//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 30
#define HEIGHT 20
#define NUM_ENEMIES 5

typedef struct {
    int x, y;
} Bullet;

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
} Enemy;

Player player;
Bullet bullet;
Enemy enemies[NUM_ENEMIES];
int score;

void init_game() {
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;
    bullet.x = -1;
    bullet.y = -1;
    score = 0;

    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].x = i * 5 + 3;
        enemies[i].y = 1;
    }
}

void draw() {
    system("clear");
    
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == player.y && x == player.x) {
                printf("^");
            } else if (y == bullet.y && x == bullet.x) {
                printf("|");
            } else {
                int isEnemy = 0;
                for (int i = 0; i < NUM_ENEMIES; i++) {
                    if (y == enemies[i].y && x == enemies[i].x) {
                        printf("X");
                        isEnemy = 1;
                    }
                }
                if (!isEnemy) {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

int kbhit() {
    struct termios oldt, newt;
    int ch;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~ICANON;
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

void update() {
    if (bullet.y > 0) {
        bullet.y--;
    }

    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (bullet.x == enemies[i].x && bullet.y == enemies[i].y) {
            // Hit!
            score += 10;
            bullet.y = -1; // Reset bullet
            enemies[i].x = -1; // Mark enemy as "destroyed"
            enemies[i].y = -1; // Mark enemy as "destroyed"
        }
    }

    // Reset enemy positions
    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (enemies[i].x == -1) {
            enemies[i].x = rand() % (WIDTH - 2) + 1;
            enemies[i].y = rand() % (HEIGHT / 2);
        }
    }
}

int main() {
    char command;
    init_game();

    while (1) {
        draw();

        if (kbhit()) {
            command = getchar();
            if (command == 'a' && player.x > 0) {
                player.x--;
            } else if (command == 'd' && player.x < WIDTH - 1) {
                player.x++;
            } else if (command == ' ' && bullet.y == -1) {
                bullet.x = player.x;
                bullet.y = player.y - 1;
            } else if (command == 'q') {
                break; // Quit the game
            }
        }

        update();

        usleep(200000); // Game tick delay
    }

    printf("Game Over! Your score: %d\n", score);
    return 0;
}