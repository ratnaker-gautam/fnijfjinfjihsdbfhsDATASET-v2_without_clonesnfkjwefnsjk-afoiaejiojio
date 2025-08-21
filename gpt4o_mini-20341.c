//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <signal.h>

#define WIDTH 40
#define HEIGHT 20
#define MAX_INVADERS 10

typedef struct {
    int x, y;
    int alive;
} Invader;

typedef struct {
    int x, y;
} Player;

Invader invaders[MAX_INVADERS];
Player player;
int score = 0;
int running = 1;

void setup() {
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;

    for (int i = 0; i < MAX_INVADERS; i++) {
        invaders[i].x = i * 4 + 2;
        invaders[i].y = 1;
        invaders[i].alive = 1;
    }
}

void draw() {
    system("clear");
    
    // Draw the player
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == player.y && j == player.x) {
                printf("A");
            } else {
                int found = 0;
                for (int k = 0; k < MAX_INVADERS; k++) {
                    if (invaders[k].alive && invaders[k].x == j && invaders[k].y == i) {
                        printf("V");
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
    printf("Score: %d\n", score);
}

void cleanup(int signum) {
    running = 0;
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_SETFL, fcntl(STDIN_FILENO, F_GETFL) | O_NONBLOCK);

    int ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }

    return 0;
}

void input() {
    if (kbhit()) {
        char c = getchar();
        if (c == 'a' && player.x > 0) {
            player.x--;
        } else if (c == 'd' && player.x < WIDTH - 1) {
            player.x++;
        } else if (c == 'q') {
            running = 0;
        }
    }
}

void update() {
    for (int i = 0; i < MAX_INVADERS; i++) {
        if (invaders[i].alive) {
            invaders[i].y++;
            if (invaders[i].y >= HEIGHT) {
                running = 0; // Game over
            }
            if (invaders[i].y == player.y && invaders[i].x == player.x) {
                running = 0; // Player hit
            }
        }
    }
}

void shoot() {
    static int bullet_y = HEIGHT;
    static int bullet_x = -1;

    if (bullet_y == HEIGHT) {
        bullet_x = player.x;
        bullet_y = player.y - 1;
    } else {
        bullet_y--;
        for (int i = 0; i < MAX_INVADERS; i++) {
            if (invaders[i].alive && invaders[i].x == bullet_x && invaders[i].y == bullet_y) {
                invaders[i].alive = 0;
                score += 10;
                bullet_y = HEIGHT; // Reset the bullet
            }
        }
    }
}

int main() {
    signal(SIGINT, cleanup);
    setup();

    while (running) {
        draw();
        input();
        shoot();
        update();
        usleep(100000); // Sleep for 100 ms
    }

    printf("Game Over! Your final score: %d\n", score);
    return 0;
}