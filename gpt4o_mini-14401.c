//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define INVADERS 5

char buffer[HEIGHT][WIDTH];

void init_game() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            buffer[y][x] = ' ';
        }
    }
}

void draw_border() {
    for (int x = 0; x < WIDTH; x++) {
        buffer[0][x] = '#';
        buffer[HEIGHT - 1][x] = '#';
    }
    for (int y = 0; y < HEIGHT; y++) {
        buffer[y][0] = '#';
        buffer[y][WIDTH - 1] = '#';
    }
}

void display() {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(buffer[y][x]);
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

void place_invaders(int row) {
    for (int i = 0; i < INVADERS; i++) {
        buffer[row][i * 7 + 1] = 'V'; // places invaders in a row
    }
}

void move_player(int *player_x, int direction) {
    buffer[HEIGHT - 2][*player_x] = ' ';
    *player_x += direction;
    if (*player_x < 1) *player_x = 1; // left boundary
    if (*player_x > WIDTH - 2) *player_x = WIDTH - 2; // right boundary
    buffer[HEIGHT - 2][*player_x] = '^'; // player ship
}

int main() {
    int player_x = WIDTH / 2;

    init_game();
    draw_border();
    place_invaders(1);
    buffer[HEIGHT - 2][player_x] = '^'; // place player ship
    display();

    while (1) {
        int input = getch();
        if (input == 'q') {
            break; // exit game
        }

        if (input == 'a') {
            move_player(&player_x, -1); // move left
        }
        if (input == 'd') {
            move_player(&player_x, 1); // move right
        }

        display();
    }

    return 0;
}