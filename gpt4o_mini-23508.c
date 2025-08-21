//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define MAX_INVADERS 10
#define EMPTY ' '
#define SPACESHIP 'A'
#define INVADER 'O'
#define LASER '|'

char screen[HEIGHT][WIDTH + 1];
int spaceship_pos = WIDTH / 2;

struct Invader {
    int x, y;
};

struct Invader invaders[MAX_INVADERS];

void init_screen() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = EMPTY;
        }
        screen[i][WIDTH] = '\0';
    }
}

void draw_spaceship() {
    screen[HEIGHT - 1][spaceship_pos] = SPACESHIP;
}

void draw_invaders() {
    for (int i = 0; i < MAX_INVADERS; i++) {
        if (invaders[i].y < HEIGHT) {
            screen[invaders[i].y][invaders[i].x] = INVADER;
        }
    }
}

void erase_spaceship() {
    screen[HEIGHT - 1][spaceship_pos] = EMPTY;
}

void erase_invaders() {
    for (int i = 0; i < MAX_INVADERS; i++) {
        if (invaders[i].y < HEIGHT) {
            screen[invaders[i].y][invaders[i].x] = EMPTY;
        }
    }
}

void update_invaders() {
    for (int i = 0; i < MAX_INVADERS; i++) {
        invaders[i].y++;
        if (invaders[i].y == HEIGHT) {
            invaders[i].x = rand() % WIDTH;
            invaders[i].y = 0; // respawn at top
        }
    }
}

void fire_laser(int laser_pos) {
    for (int y = HEIGHT - 2; y >= 0; y--) {
        if (screen[y][laser_pos] == EMPTY) {
            screen[y][laser_pos] = LASER;
            break;
        }
    }
}

void move_lasers() {
    for (int y = HEIGHT - 2; y >= 0; y--) {
        for (int j = 0; j < WIDTH; j++) {
            if (screen[y][j] == LASER) {
                if (y - 1 >= 0) {
                    screen[y][j] = EMPTY;
                    screen[y - 1][j] = LASER;
                } else {
                    screen[y][j] = EMPTY;
                }
            }
        }
    }
}

int kbhit(void) {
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

void clear_screen() {
    printf("\033[H\033[J");
}

void render() {
    clear_screen();
    for (int i = 0; i < HEIGHT; i++) {
        printf("%s\n", screen[i]);
    }
}

void surreal_invaders() {
    for (int i = 0; i < MAX_INVADERS; i++) {
        if (invaders[i].y < HEIGHT) {
            if (rand() % 10 < 3) {
                invaders[i].x = rand() % WIDTH; // Randomly change x position
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_screen();
    for (int i = 0; i < MAX_INVADERS; i++) {
        invaders[i].x = rand() % WIDTH;
        invaders[i].y = 0;
    }

    while (1) {
        erase_spaceship();
        erase_invaders();
        update_invaders();
        surreal_invaders();
        
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a' && spaceship_pos > 0) {
                spaceship_pos--;
            } else if (ch == 'd' && spaceship_pos < WIDTH - 1) {
                spaceship_pos++;
            } else if (ch == ' ') {
                fire_laser(spaceship_pos);
            }
        }

        draw_spaceship();
        draw_invaders();
        move_lasers();
        render();

        usleep(100000); // 10 FPS
    }

    return 0;
}