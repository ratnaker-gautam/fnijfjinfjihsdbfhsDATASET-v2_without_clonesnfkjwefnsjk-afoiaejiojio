//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define MAX_INVADERS 50

typedef struct {
    int x, y;
    int active;
} Invader;

typedef struct {
    int x, y;
    int alive;
} Player;

Invader invaders[MAX_INVADERS];
Player player;

void init_game() {
    for (int i = 0; i < MAX_INVADERS; i++) {
        invaders[i].x = (i % 10) * 4 + 2; // position them in a grid
        invaders[i].y = (i / 10);
        invaders[i].active = 1; // active by default
    }
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;
    player.alive = 1;
}

void draw() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == player.y && j == player.x) {
                printf("A"); // player
            } else {
                int found = 0;
                for (int k = 0; k < MAX_INVADERS; k++) {
                    if (invaders[k].active && invaders[k].y == i && invaders[k].x == j) {
                        printf("V"); // invader
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }
}

int kbhit() {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &newt);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &oldt);
    if (ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void move_invaders() {
    for (int i = 0; i < MAX_INVADERS; i++) {
        if (invaders[i].active) {
            invaders[i].y += 1; // move down
            if (invaders[i].y >= HEIGHT) {
                invaders[i].active = 0; // mark as inactive
            }
        }
    }
}

void shoot() {
    for (int j = 0; j < MAX_INVADERS; j++) {
        if (invaders[j].active && invaders[j].x == player.x && invaders[j].y == player.y - 1) {
            invaders[j].active = 0; // hit invader
            break;
        }
    }
}

int main() {
    init_game();
    while (player.alive) {
        draw();
        usleep(200000); // delay to slow down the game

        move_invaders();

        if (kbhit()) {
            char c = getchar();
            if (c == 'a' && player.x > 0) {
                player.x--; // move left
            } else if (c == 'd' && player.x < WIDTH - 1) {
                player.x++; // move right
            } else if (c == ' ') {
                shoot(); // shoot
            } else if (c == 'q') {
                break; // quit the game
            }
        }
    }
    printf("Game Over!\n");
    return 0;
}