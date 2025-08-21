//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <signal.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_INVADERS 5

typedef struct {
    int x, y;
    int alive;
} Invader;

typedef struct {
    int x, y;
    int alive;
} Player;

typedef struct {
    int x, y;
    int alive;
} Bullet;

Player player;
Bullet bullet;
Invader invaders[NUM_INVADERS];
int score = 0;
int gameRunning = 1;

void init_game() {
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;
    player.alive = 1;

    for (int i = 0; i < NUM_INVADERS; i++) {
        invaders[i].x = i * (WIDTH / NUM_INVADERS);
        invaders[i].y = 1;
        invaders[i].alive = 1;
    }

    bullet.alive = 0;
}

void draw() {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == player.y && x == player.x) {
                printf("^");
            } else if (bullet.alive && y == bullet.y && x == bullet.x) {
                printf("|");
            } else {
                int invader_drawn = 0;
                for (int i = 0; i < NUM_INVADERS; i++) {
                    if (invaders[i].alive && y == invaders[i].y && x == invaders[i].x) {
                        printf("X");
                        invader_drawn = 1;
                        break;
                    }
                }
                if (!invader_drawn) {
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
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    int oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    int c = getchar(); 

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    
    if(c != EOF) {
        ungetc(c, stdin);
        return 1;
    }

    return 0;
}

void shoot() {
    if (!bullet.alive) {
        bullet.x = player.x;
        bullet.y = player.y - 1;
        bullet.alive = 1;
    }
}

void update_bullet() {
    if (bullet.alive) {
        if (bullet.y > 0) {
            bullet.y--;
        } else {
            bullet.alive = 0;
        }
        
        for (int i = 0; i < NUM_INVADERS; i++) {
            if (invaders[i].alive && bullet.x == invaders[i].x && bullet.y == invaders[i].y) {
                bullet.alive = 0;
                invaders[i].alive = 0;
                score += 10;
            }
        }
    }
}

void update_invaders() {
    for (int i = 0; i < NUM_INVADERS; i++) {
        if (invaders[i].alive) {
            if (invaders[i].y < HEIGHT - 1) {
                invaders[i].y++;
            } else {
                gameRunning = 0; // End game if invader reached bottom
            }
        }
    }
}

void handle_input() {
    if (kbhit()) {
        char c = getchar();
        if (c == 'a' && player.x > 0) {
            player.x--;
        } else if (c == 'd' && player.x < WIDTH - 1) {
            player.x++;
        } else if (c == ' ') {
            shoot();
        } else if (c == 'q') {
            gameRunning = 0;
        }
    }
}

void game_loop() {
    while (gameRunning) {
        draw();
        handle_input();
        update_bullet();
        update_invaders();
        usleep(100000); // Slow down the loop
    }
}

int main() {
    init_game();
    game_loop();
    printf("Game Over! Your final score was: %d\n", score);
    return 0;
}