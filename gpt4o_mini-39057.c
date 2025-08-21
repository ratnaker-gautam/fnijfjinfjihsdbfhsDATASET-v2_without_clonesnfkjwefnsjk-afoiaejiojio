//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 30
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
    int alive;
} Player;

void clearScreen() {
    printf("\033[H\033[J");
}

void setup() {
    system("clear");
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int result;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    result = read(STDIN_FILENO, &ch, 1);
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if(result == 1) {
        return ch;
    }

    return 0;
}

void initializeGame(Player *player, Invader invaders[], int num_invaders) {
    player->pos.x = WIDTH / 2;
    player->pos.y = HEIGHT - 1;
    player->alive = 1;

    for(int i = 0; i < num_invaders; i++) {
        invaders[i].pos.x = i * 5 + 1;
        invaders[i].pos.y = 1;
        invaders[i].alive = 1;
    }
}

void render(Player *player, Invader invaders[], int num_invaders) {
    clearScreen();
    for(int y = 0; y < HEIGHT; y++) {
        for(int x = 0; x < WIDTH; x++) {
            if(x == player->pos.x && y == player->pos.y) {
                printf("A");
            } else {
                int invaderFound = 0;
                for(int i = 0; i < num_invaders; i++) {
                    if(invaders[i].alive && invaders[i].pos.x == x && invaders[i].pos.y == y) {
                        printf("V");
                        invaderFound = 1;
                        break;
                    }
                }
                if(!invaderFound) {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }
}

void movePlayer(Player *player, char direction) {
    if (direction == 'a' && player->pos.x > 0) {
        player->pos.x--;
    }
    else if (direction == 'd' && player->pos.x < WIDTH - 1) {
        player->pos.x++;
    }
}

void moveInvaders(Invader invaders[], int num_invaders) {
    for(int i = 0; i < num_invaders; i++) {
        if(invaders[i].alive) {
            invaders[i].pos.y++;
            if(invaders[i].pos.y >= HEIGHT) {
                invaders[i].alive = 0; // Invader goes off screen
            }
        }
    }
}

int main() {
    Player player;
    Invader invaders[NUM_INVADERS];
    char input;

    srand(time(NULL));
    initializeGame(&player, invaders, NUM_INVADERS);

    while (player.alive) {
        render(&player, invaders, NUM_INVADERS);
        if (kbhit()) {
            input = kbhit();
            if (input == 'a' || input == 'd') {
                movePlayer(&player, input);
            }
            if (input == 'q') {
                player.alive = 0; // Quit game
            }
        }

        moveInvaders(invaders, NUM_INVADERS);
        usleep(200000); // Slow down the loop
    }

    printf("Game Over!\n");
    return 0;
}