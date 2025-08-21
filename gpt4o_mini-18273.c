//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define NUM_INVADERS 5

char screen[HEIGHT][WIDTH + 1];
int player_x = WIDTH / 2;
int invader_x[NUM_INVADERS];
int invader_y[NUM_INVADERS];
int game_over = 0;

void setup() {
    for (int i = 0; i < NUM_INVADERS; i++) {
        invader_x[i] = i * 2;
        invader_y[i] = 0;
    }
}

void draw() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = ' ';
        }
    }

    for (int i = 0; i < NUM_INVADERS; i++) {
        if (invader_y[i] < HEIGHT) {
            screen[invader_y[i]][invader_x[i]] = 'I';
        }
    }

    screen[HEIGHT - 1][player_x] = '^';

    for (int i = 0; i < HEIGHT; i++) {
        screen[i][WIDTH] = '\0';
        printf("%s\n", screen[i]);
    }
}

void update_invaders() {
    for (int i = 0; i < NUM_INVADERS; i++) {
        if (invader_y[i] < HEIGHT - 1) {
            invader_y[i]++;
        } else {
            game_over = 1;
        }
    }
}

int kbhit() {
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

void input() {
    if (kbhit()) {
        char c = getchar();
        if (c == 'a' && player_x > 0) {
            player_x--;
        } else if (c == 'd' && player_x < WIDTH - 1) {
            player_x++;
        } else if (c == 'q') {
            game_over = 1;
        }
    }
}

void game_logic() {
    update_invaders();
}

int main() {
    setup();

    while (!game_over) {
        draw();
        input();
        game_logic();
        usleep(200000);
    }

    printf("Game Over!\n");
    return 0;
}