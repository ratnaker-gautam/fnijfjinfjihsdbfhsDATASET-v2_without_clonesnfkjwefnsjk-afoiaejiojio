//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 30
#define HEIGHT 15
#define NUM_INVADERS 5

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x[NUM_INVADERS];
    int y[NUM_INVADERS];
    int alive[NUM_INVADERS];
} Invader;

void initPlayer(Player *player) {
    player->x = WIDTH / 2;
    player->y = HEIGHT - 1; // Bottom row
}

void initInvaders(Invader *invaders) {
    for (int i = 0; i < NUM_INVADERS; i++) {
        invaders->x[i] = i * 5 + 2; // Spread out invaders
        invaders->y[i] = 1; // Starting row
        invaders->alive[i] = 1; // Alive
    }
}

void draw(Player *player, Invader *invaders) {
    system("clear"); // Clear the screen

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == player->x && y == player->y) {
                printf("A"); // Player representation
            } else {
                int isInvader = 0;
                for (int i = 0; i < NUM_INVADERS; i++) {
                    if (invaders->alive[i] && x == invaders->x[i] && y == invaders->y[i]) {
                        printf("V"); // Invader representation
                        isInvader = 1;
                        break;
                    }
                }
                if (!isInvader) {
                    printf(" "); // Empty space
                }
            }
        }
        printf("\n");
    }
}

int kbhit(void) {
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

void updateInvaders(Invader *invaders) {
    for (int i = 0; i < NUM_INVADERS; i++) {
        if (invaders->alive[i]) {
            invaders->y[i]++; // Move invaders down
            if (invaders->y[i] >= HEIGHT) {
                invaders->alive[i] = 0; // Mark as dead if they reach the bottom
            }
        }
    }
}

int main() {
    Player player;
    Invader invaders;

    initPlayer(&player);
    initInvaders(&invaders);

    while (1) {
        draw(&player, &invaders);
        
        if (kbhit()) {
            char ch = kbhit();
            if (ch == 'a' && player.x > 0) {
                player.x--; // Move left
            } else if (ch == 'd' && player.x < WIDTH - 1) {
                player.x++; // Move right
            }
        }
        
        updateInvaders(&invaders);
        
        usleep(200000); // Frame delay
    }
    
    return 0;
}