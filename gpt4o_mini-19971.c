//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define ALIEN_ROWS 3
#define ALIEN_COLS 10
#define INITIAL_SHIELD 3

char screen[HEIGHT][WIDTH];
int player_pos = WIDTH / 2;
int shield = INITIAL_SHIELD;
int alien_direction = 1;

typedef struct {
    int x, y;
    int alive;
} Bullet;

Bullet bullet;

void init_screen() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = ' ';
        }
    }
}

void draw_border() {
    for (int i = 0; i < WIDTH; i++) {
        screen[0][i] = '#';
        screen[HEIGHT - 1][i] = '#';
    }
    for (int i = 0; i < HEIGHT; i++) {
        screen[i][0] = '#';
        screen[i][WIDTH - 1] = '#';
    }
}

void draw_player() {
    screen[HEIGHT - 2][player_pos] = '^';
}

void draw_bullet() {
    if (bullet.alive) {
        screen[bullet.y][bullet.x] = '|';
    }
}

void draw_aliens() {
    for (int i = 0; i < ALIEN_ROWS; i++) {
        for (int j = 0; j < ALIEN_COLS; j++) {
            if ((i + j) % 2 == 0) {
                screen[i + 1][j + 1] = '*';
            }
        }
    }
}

void render() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(screen[i][j]);
        }
        putchar('\n');
    }
    printf("Shield: %d\n", shield);
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);
    int ch = getchar();
    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void check_collision() {
    if (bullet.alive) {
        for (int i = 0; i < ALIEN_ROWS; i++) {
            for (int j = 0; j < ALIEN_COLS; j++) {
                if (screen[i + 1][j + 1] == '*' && bullet.x == j + 1 && bullet.y == i + 1) {
                    screen[i + 1][j + 1] = ' ';
                    bullet.alive = 0;
                }
            }
        }
    }
}

void update_bullet() {
    if (bullet.alive) {
        bullet.y--;// Move the bullet upwards
        if (bullet.y < 1) {
            bullet.alive = 0; // Bullet goes off screen
        }
    }
}

int main() {
    init_screen();
    draw_border();
    bullet.alive = 0;

    while (1) {
        init_screen();
        draw_border();
        draw_aliens();
        draw_player();
        draw_bullet();
        render();

        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a' && player_pos > 1) {
                player_pos--;
            }
            if (ch == 'd' && player_pos < WIDTH - 2) {
                player_pos++;
            }
            if (ch == ' ' && !bullet.alive) {
                bullet.x = player_pos;
                bullet.y = HEIGHT - 3;
                bullet.alive = 1;
            }
        }

        update_bullet();
        check_collision();
        usleep(100000); // Sleep for a while to control speed
    }

    return 0;
}