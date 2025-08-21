//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define MAX_INVADERS 10

typedef struct {
    int x;
    int y;
    int alive;
} Invader;

typedef struct {
    int x;
    int y;
} Player;

void setupGame(Invader invaders[], Player *player);
void draw(Player player, Invader invaders[], int score);
void inputHandling(Player *player);
void updateInvaders(Invader invaders[], int *invaderDirection);
int kbhit();
void clearScreen();

int main() {
    Invader invaders[MAX_INVADERS];
    Player player;
    int score = 0;
    int invaderDirection = 1; // 1 for right, -1 for left

    setupGame(invaders, &player);

    while (1) {
        clearScreen();
        draw(player, invaders, score);
        inputHandling(&player);
        updateInvaders(invaders, &invaderDirection);

        // Check for collisions
        for (int i = 0; i < MAX_INVADERS; i++) {
            if (invaders[i].alive && invaders[i].y >= HEIGHT - 1) {
                printf("Game Over! Final Score: %d\n", score);
                return 0;
            }
        }
        usleep(200000); // Sleep for a short duration
    }

    return 0;
}

void setupGame(Invader invaders[], Player *player) {
    player->x = WIDTH / 2;
    player->y = HEIGHT - 1;

    for (int i = 0; i < MAX_INVADERS; i++) {
        invaders[i].x = i * 4 + 2; // Spread out the invaders
        invaders[i].y = 1;
        invaders[i].alive = 1;
    }
}

void draw(Player player, Invader invaders[], int score) {
    printf("Score: %d\n", score);
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == player.y && x == player.x) {
                printf("A"); // Player representation
            } else {
                int invaderPrinted = 0;

                for (int i = 0; i < MAX_INVADERS; i++) {
                    if (invaders[i].alive && invaders[i].x == x && invaders[i].y == y) {
                        printf("V"); // Invader representation
                        invaderPrinted = 1;
                        break;
                    }
                }

                if (!invaderPrinted) {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }
}

void inputHandling(Player *player) {
    if (kbhit()) {
        char c = getchar();
        if (c == 'a' && player->x > 0) {
            player->x--; // Move left
        } else if (c == 'd' && player->x < WIDTH - 1) {
            player->x++; // Move right
        }
    }
}

void updateInvaders(Invader invaders[], int *invaderDirection) {
    for (int i = 0; i < MAX_INVADERS; i++) {
        if (invaders[i].alive) {
            invaders[i].x += *invaderDirection;

            if (invaders[i].x <= 0 || invaders[i].x >= WIDTH - 1) {
                *invaderDirection *= -1; // Change direction
                for (int j = 0; j < MAX_INVADERS; j++) {
                    invaders[j].y++; // Move downwards
                }
                break;
            }
        }
    }
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    int ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    
    return 0;
}

void clearScreen() {
    printf("\033[H\033[J"); // ANSI escape codes to clear the screen
}