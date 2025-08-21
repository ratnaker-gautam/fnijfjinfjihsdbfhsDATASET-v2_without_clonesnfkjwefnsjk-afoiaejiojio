//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_INVADERS 5

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    int alive;
} Invader;

typedef struct {
    Position pos;
} Player;

void initializeInvaders(Invader invaders[], int n) {
    for (int i = 0; i < n; i++) {
        invaders[i].pos.x = i * 7 + 1;  // Spacing out invaders
        invaders[i].pos.y = 1;
        invaders[i].alive = 1;
    }
}

void initializePlayer(Player* player) {
    player->pos.x = WIDTH / 2;
    player->pos.y = HEIGHT - 1;
}

void draw(Player player, Invader invaders[], int n) {
    system("clear");
    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\n");

    for (int y = 0; y < HEIGHT; y++) {
        printf("#");
        for (int x = 0; x < WIDTH; x++) {
            if (player.pos.x == x && player.pos.y == y) {
                printf("P");
            } else {
                int isInvader = 0;
                for (int i = 0; i < n; i++) {
                    if (invaders[i].alive && invaders[i].pos.x == x && invaders[i].pos.y == y) {
                        printf("I");
                        isInvader = 1;
                        break;
                    }
                }
                if (!isInvader) printf(" ");
            }
        }
        printf("#\n");
    }

    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\n");
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int res;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    res = read(STDIN_FILENO, &ch, 1);
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    return res > 0 ? ch : 0;
}

void updateInvaders(Invader invaders[], int n) {
    for (int i = 0; i < n; i++) {
        if (invaders[i].alive) {
            invaders[i].pos.y += 1;  // Move invaders downwards
            if (invaders[i].pos.y >= HEIGHT) {
                invaders[i].alive = 0; // Remove dead invaders
            }
        }
    }
}

int main() {
    Player player;
    Invader invaders[NUM_INVADERS];
    char input;

    initializePlayer(&player);
    initializeInvaders(invaders, NUM_INVADERS);

    while (1) {
        draw(player, invaders, NUM_INVADERS);

        if (kbhit()) {
            input = kbhit();
            if (input == 'a' && player.pos.x > 0) {
                player.pos.x--;
            } else if (input == 'd' && player.pos.x < WIDTH - 1) {
                player.pos.x++;
            } else if (input == 'q') {
                break; // Quit game
            }
        }

        updateInvaders(invaders, NUM_INVADERS);
        usleep(200000); // Control game speed
    }

    return 0;
}