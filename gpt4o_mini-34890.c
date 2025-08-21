//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define MAX_ALIENS 30
#define SCREEN_WIDTH 40
#define SCREEN_HEIGHT 20

typedef struct {
    int x, y;
    int alive;
} Alien;

typedef struct {
    int x, y;
    int alive;
} Player;

Player player;
Alien aliens[MAX_ALIENS];

void setup() {
    player.x = SCREEN_WIDTH / 2;
    player.y = SCREEN_HEIGHT - 1;
    player.alive = 1;

    for (int i = 0; i < MAX_ALIENS; i++) {
        aliens[i].x = rand() % SCREEN_WIDTH;
        aliens[i].y = rand() % (SCREEN_HEIGHT / 2);
        aliens[i].alive = 1;
    }
}

void draw() {
    system("clear");
    for (int i = 0; i < SCREEN_HEIGHT; i++) {
        for (int j = 0; j < SCREEN_WIDTH; j++) {
            if (i == player.y && j == player.x) {
                printf("A"); // Player
            } else {
                int isAlien = 0;
                for (int k = 0; k < MAX_ALIENS; k++) {
                    if (aliens[k].alive && aliens[k].x == j && aliens[k].y == i) {
                        printf("V"); // Alien
                        isAlien = 1;
                        break;
                    }
                }
                if (!isAlien) {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int r;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    r = read(STDIN_FILENO, &ch, 1);
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
  
    return r > 0 ? ch : 0;
}

void updatePositions() {
    for (int i = 0; i < MAX_ALIENS; i++) {
        if (aliens[i].alive) {
            aliens[i].y++;
            if (aliens[i].y >= SCREEN_HEIGHT) {
                aliens[i].alive = 0; // Alien escapes
            }
        }
    }
}

int main() {
    srand(time(NULL));
    setup();

    while (player.alive) {
        draw();
        updatePositions();

        int ch = kbhit();
        if (ch) {
            switch (ch) {
                case 'a':
                    if (player.x > 0) player.x--;
                    break;
                case 'd':
                    if (player.x < SCREEN_WIDTH - 1) player.x++;
                    break;
                case 'q':
                    player.alive = 0; // Quit game
                    break;
            }
        }
        usleep(100000); // Speed up the loop
    }

    printf("Game Over!\n");
    return 0;
}