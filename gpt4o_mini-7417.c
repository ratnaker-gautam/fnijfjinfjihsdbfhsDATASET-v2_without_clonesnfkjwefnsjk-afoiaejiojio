//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 30
#define HEIGHT 20
#define NUM_ENEMIES 5

char screen[HEIGHT][WIDTH + 1];
int player_pos = WIDTH / 2;

struct Enemy {
    int x;
    int y;
} enemies[NUM_ENEMIES];

void initialize() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = ' ';
        }
        screen[i][WIDTH] = '\0';
    }
    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].x = rand() % (WIDTH - 2) + 1;
        enemies[i].y = rand() % (HEIGHT / 2);
    }
}

void draw() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = ' ';
        }
    }
    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (enemies[i].y < HEIGHT) {
            screen[enemies[i].y][enemies[i].x] = 'X'; // enemy representation
        }
    }
    screen[HEIGHT - 1][player_pos] = 'A'; // player representation
    for (int i = 0; i < HEIGHT; i++) {
        printf("%s\n", screen[i]);
    }
}

int kbhit() {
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

void update() {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (enemies[i].y < HEIGHT - 1) {
            enemies[i].y++;
        }
    }
}

void move_player(int direction) {
    player_pos += direction;
    if (player_pos < 1) player_pos = 1;
    if (player_pos >= WIDTH - 1) player_pos = WIDTH - 2;
}

int main() {
    srand(time(NULL));
    initialize();

    while (1) {
        draw();
        update();

        if (kbhit()) {
            char key = getchar();
            if (key == 'a') {
                move_player(-1);
            }
            else if (key == 'd') {
                move_player(1);
            }
            else if (key == 'q') {
                break; // exit the game
            }
        }

        usleep(200000); // sleep for 200 milliseconds
    }

    return 0;
}