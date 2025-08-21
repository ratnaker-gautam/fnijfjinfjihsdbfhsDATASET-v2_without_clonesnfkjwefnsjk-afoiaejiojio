//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define ALIEN_COUNT 5

char screen[HEIGHT][WIDTH];
int shooter_pos = WIDTH / 2;
int aliens[ALIEN_COUNT];
int game_over = 0;

void clear_screen() {
    printf("\033[H\033[J");
}

void draw_screen() {
    clear_screen();
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", screen[y][x]);
        }
        printf("\n");
    }
}

void reset_screen() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            screen[y][x] = ' ';
        }
    }
}

void place_shooter() {
    screen[HEIGHT - 1][shooter_pos] = '^';
}

void place_aliens() {
    for (int i = 0; i < ALIEN_COUNT; i++) {
        screen[1][i * (WIDTH / ALIEN_COUNT)] = 'M';
        aliens[i] = i * (WIDTH / ALIEN_COUNT);
    }
}

void shoot() {
    for (int y = HEIGHT - 2; y >= 0; y--) {
        if (screen[y][shooter_pos] == 'M') {
            screen[y][shooter_pos] = ' ';
            break;
        }
    }
}

void move_shooter(int direction) {
    screen[HEIGHT - 1][shooter_pos] = ' ';
    if ((shooter_pos + direction >= 0) && (shooter_pos + direction < WIDTH)) {
        shooter_pos += direction;
    }
    screen[HEIGHT - 1][shooter_pos] = '^';
}

void drop_aliens() {
    for (int i = 0; i < ALIEN_COUNT; i++) {
        int y = 1;  // Aliens move down one row
        if (aliens[i] < HEIGHT - 1) {
            screen[y][aliens[i]] = 'M';
            aliens[i] = aliens[i];  // Position remains the same (checking for game over below)
        } else {
            game_over = 1;  // Aliens have reached the shooter
        }
    }
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char ch;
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

int main() {
    reset_screen();
    place_shooter();
    place_aliens();

    while (!game_over) {
        draw_screen();

        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a') {
                move_shooter(-1);
            } else if (ch == 'd') {
                move_shooter(1);
            } else if (ch == ' ') {
                shoot();
            }
        }

        drop_aliens();
        usleep(200000); // Sleep for a bit
    }

    printf("Game Over! The aliens have landed.\n");
    return 0;
}