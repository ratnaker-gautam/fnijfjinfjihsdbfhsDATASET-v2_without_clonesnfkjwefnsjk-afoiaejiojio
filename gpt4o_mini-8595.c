//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_ENEMIES 5

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    int alive;
} Player;

typedef struct {
    Position pos[NUM_ENEMIES];
    int alive[NUM_ENEMIES];
} Enemies;

Player player;
Enemies enemies;

void init_game() {
    player.pos.x = WIDTH / 2;
    player.pos.y = HEIGHT - 1;
    player.alive = 1;

    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies.pos[i].x = i * 7 + 5;
        enemies.pos[i].y = 2;
        enemies.alive[i] = 1;
    }
}

void draw() {
    printf("\033[H\033[J"); // Clear screen
    for (int i = 0; i < WIDTH; i++) printf("#");
    printf("\n");

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == player.pos.x && y == player.pos.y) {
                printf("P");
            } else {
                int enemy_found = 0;
                for (int i = 0; i < NUM_ENEMIES; i++) {
                    if (enemies.alive[i] && enemies.pos[i].x == x && enemies.pos[i].y == y) {
                        printf("E");
                        enemy_found = 1;
                        break;
                    }
                }
                if (!enemy_found) printf(" ");
            }
        }
        printf("\n");
    }
    
    for (int i = 0; i < WIDTH; i++) printf("#");
    printf("\n");
    printf("Controls: A (left), D (right), Q (quit)\n");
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

    if(r == 1) {
        return ch;
    }

    return 0;
}

void move_player(int direction) {
    if (direction == -1 && player.pos.x > 0) { // move left
        player.pos.x--;
    }
    if (direction == 1 && player.pos.x < WIDTH - 1) { // move right
        player.pos.x++;
    }
}

void enemy_wave() {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (enemies.alive[i]) {
            enemies.pos[i].y++;
            if (enemies.pos[i].y >= HEIGHT) {
                player.alive = 0; // If any enemy reaches the bottom, player loses
            }
        }
    }
}

int main() {
    init_game();
    int input;

    while (player.alive) {
        draw();
        enemy_wave();
        
        if ((input = kbhit())) {
            if (input == 'a' || input == 'A') {
                move_player(-1);
            } else if (input == 'd' || input == 'D') {
                move_player(1);
            } else if (input == 'q' || input == 'Q') {
                break; // exit game
            }
        }

        usleep(200000); // slower game speed
    }

    printf("Game Over!\n");
    return 0;
}