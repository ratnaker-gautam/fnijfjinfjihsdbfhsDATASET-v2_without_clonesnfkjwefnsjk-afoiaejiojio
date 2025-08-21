//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <signal.h>

#define WIDTH 30
#define HEIGHT 20
#define MAX_INVADERS 10

enum { EMPTY, PLAYER, INVADER, BULLET };

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    int type;
} Entity;

Entity player;
Entity invaders[MAX_INVADERS];
Entity bullet;
int invader_count = 0;
int bullet_active = 0;

void setup() {
    player.pos.x = WIDTH / 2;
    player.pos.y = HEIGHT - 1;
    player.type = PLAYER;

    // Setup invaders
    for (int i = 0; i < MAX_INVADERS; i++) {
        invaders[i].type = INVADER;
        invaders[i].pos.x = (i % 10) * 3 + 1; // Spread them out horizontally
        invaders[i].pos.y = (i / 10) + 1; // Line them in rows 
        invader_count++;
    }
}

void draw() {
    system("clear"); // Clear the console

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == player.pos.x && y == player.pos.y) {
                printf("P");
            } else if (bullet_active && x == bullet.pos.x && y == bullet.pos.y) {
                printf("^");
            } else {
                int found = 0;
                for (int i = 0; i < invader_count; i++) {
                    if (x == invaders[i].pos.x && y == invaders[i].pos.y) {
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
}

void update() {
    if (bullet_active) {
        bullet.pos.y--;
        if (bullet.pos.y < 0) {
            bullet_active = 0;
        }

        // Check for bullet collision with invaders
        for (int i = 0; i < invader_count; i++) {
            if (bullet.pos.x == invaders[i].pos.x && bullet.pos.y == invaders[i].pos.y) {
                invaders[i].type = EMPTY;
                bullet_active = 0;
                invader_count--;
            }
        }
    }
}

void move_player(int direction) {
    if (direction == -1 && player.pos.x > 0) {
        player.pos.x--;
    } else if (direction == 1 && player.pos.x < WIDTH - 1) {
        player.pos.x++;
    }
}

void shoot() {
    if (!bullet_active) {
        bullet.pos.x = player.pos.x;
        bullet.pos.y = player.pos.y - 1;
        bullet_active = 1;
    }
}

int kbhit(void) {
    struct termios oldt, newt;
    int ch;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }

    return 0;
}

void handle_exit(int sig) {
    exit(0);
}

int main() {
    signal(SIGINT, handle_exit); // Handle exit

    setup();
    while (1) {
        draw();
        if (kbhit()) {
            char c = getchar();
            if (c == 'a') {
                move_player(-1);
            } else if (c == 'd') {
                move_player(1);
            } else if (c == ' ') {
                shoot();
            }
        }
        update();
        usleep(200000); // Cause a delay
    }

    return 0;
}