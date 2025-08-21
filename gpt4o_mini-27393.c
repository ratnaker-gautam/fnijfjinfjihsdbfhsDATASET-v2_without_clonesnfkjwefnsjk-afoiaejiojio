//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define ALIEN_ROWS 3
#define ALIEN_COLS 10

typedef struct {
    int x, y;
    int alive;
} Alien;

typedef struct {
    int x, y;
    int alive;
} Player;

char screen[HEIGHT][WIDTH];
Alien aliens[ALIEN_ROWS][ALIEN_COLS];
Player player;

void init_game() {
    for (int i = 0; i < ALIEN_ROWS; i++) {
        for (int j = 0; j < ALIEN_COLS; j++) {
            aliens[i][j].x = j * 3 + 1;
            aliens[i][j].y = i + 1;
            aliens[i][j].alive = 1;
        }
    }
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;
    player.alive = 1;
}

void draw() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = ' ';
        }
    }

    for (int i = 0; i < ALIEN_ROWS; i++) {
        for (int j = 0; j < ALIEN_COLS; j++) {
            if (aliens[i][j].alive) {
                screen[aliens[i][j].y][aliens[i][j].x] = 'A';
            }
        }
    }

    if (player.alive) {
        screen[player.y][player.x] = 'P';
    }

    // Display the screen
    printf("\033[H\033[J"); // clear screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(screen[i][j]);
        }
        putchar('\n');
    }
}

int getch() {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void move_player(int dx) {
    if (player.alive) {
        player.x += dx;
        if (player.x < 1) player.x = 1;
        if (player.x >= WIDTH - 1) player.x = WIDTH - 2;
    }
}

void check_collisions() {
    for (int i = 0; i < ALIEN_ROWS; i++) {
        for (int j = 0; j < ALIEN_COLS; j++) {
            if (aliens[i][j].alive && aliens[i][j].y == HEIGHT - 1) {
                player.alive = 0; // Alien has reached the player!
            }
        }
    }
}

void drop_aliens() {
    for (int i = 0; i < ALIEN_ROWS; i++) {
        for (int j = 0; j < ALIEN_COLS; j++) {
            if (aliens[i][j].alive) {
                aliens[i][j].y++;
                if (aliens[i][j].y >= HEIGHT) {
                    aliens[i][j].alive = 0; // In case of overflow, mark dead
                }
            }
        }
    }
}

int main() {
    init_game();

    while (player.alive) {
        draw();
        usleep(200000);
        check_collisions();
        
        if (kbhit()) {
            int ch = getch();
            if (ch == 'a') {
                move_player(-1);
            } else if (ch == 'd') {
                move_player(1);
            }
        }

        drop_aliens();
    }

    printf("Game Over!\n");
    return 0;
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    int ch;
    int oldstdin = dup(STDIN_FILENO);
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