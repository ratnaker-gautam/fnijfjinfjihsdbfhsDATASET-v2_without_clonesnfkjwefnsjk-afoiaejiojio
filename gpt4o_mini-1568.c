//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <signal.h>

#define WIDTH 20
#define HEIGHT 10
#define NUM_INVADERS 5
#define TRUE 1
#define FALSE 0

typedef struct {
    int x;
    int y;
    int alive;
} Invader;

typedef struct {
    int x;
    int y;
} Player;

Player player;
Invader invaders[NUM_INVADERS];
int score = 0;
int game_over = FALSE;

void setup() {
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;

    for (int i = 0; i < NUM_INVADERS; i++) {
        invaders[i].x = i * 2;
        invaders[i].y = 1;
        invaders[i].alive = TRUE;
    }
}

void draw() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == HEIGHT - 1 && j == player.x)
                printf("A");
            else {
                int invader_found = FALSE;
                for (int k = 0; k < NUM_INVADERS; k++) {
                    if (invaders[k].alive && invaders[k].x == j && invaders[k].y == i) {
                        printf("V");
                        invader_found = TRUE;
                        break;
                    }
                }
                if (!invader_found) {
                    printf(".");
                }
            }
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

void move_invaders() {
    for (int i = 0; i < NUM_INVADERS; i++) {
        if (invaders[i].alive) {
            invaders[i].y++;
            if (invaders[i].y >= HEIGHT) {
                game_over = TRUE;
            }
        }
    }
}

void shoot() {
    for (int i = 0; i < NUM_INVADERS; i++) {
        if (invaders[i].alive && invaders[i].y == HEIGHT - 2 && player.x == invaders[i].x) {
            invaders[i].alive = FALSE;
            score++;
        }
    }
}

int kbhit(void) {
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
    return ch;
}

void cleanup(int sig) {
    game_over = TRUE;
}

int main() {
    setup();
    signal(SIGINT, cleanup);

    while (!game_over) {
        draw();
        move_invaders();
        shoot();
        
        int ch = kbhit();
        if (ch == 'a' && player.x > 0) {
            player.x--;
        }
        if (ch == 'd' && player.x < WIDTH - 1) {
            player.x++;
        }
        if (ch == ' ') {
            shoot();
        }

        usleep(200000);  // Adjust game speed here
    }

    printf("Game Over! Your score: %d\n", score);
    return 0;
}