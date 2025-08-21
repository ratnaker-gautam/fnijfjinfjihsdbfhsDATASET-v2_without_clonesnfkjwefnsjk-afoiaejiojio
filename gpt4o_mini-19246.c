//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define DRAGONS 5

typedef struct {
    int x;
    int y;
} Position;

Position knight;
Position dragons[DRAGONS];
int score = 0;

void hide_cursor() {
    printf("\e[?25l");
}

void show_cursor() {
    printf("\e[?25h");
}

void setup_dragons() {
    for (int i = 0; i < DRAGONS; i++) {
        dragons[i].x = rand() % WIDTH;
        dragons[i].y = rand() % HEIGHT / 2; // Position dragons in the upper half
    }
}

void draw() {
    system("clear");
    printf("Score: %d\n", score);

    // Draw the knight
    for (int i = 0; i < HEIGHT + 1; i++) {
        for (int j = 0; j < WIDTH + 1; j++) {
            if (i == HEIGHT) {
                if (j == knight.x) printf("K");
                else printf(" ");
            } else {
                int is_dragon = 0;
                for (int d = 0; d < DRAGONS; d++) {
                    if (dragons[d].x == j && dragons[d].y == i) {
                        printf("D");
                        is_dragon = 1;
                    }
                }
                if (!is_dragon) printf(" ");
            }
        }
        printf("\n");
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
    int c = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(c != EOF) {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

void shoot_arrow() {
    for (int i = HEIGHT - 2; i >= 0; i--) {
        for (int j = 0; j < DRAGONS; j++) {
            if (dragons[j].x == knight.x && dragons[j].y == i) {
                score++;
                dragons[j].x = -1; // Move dragon offscreen
                dragons[j].y = -1; // Move dragon offscreen
            }
        }
    }
}

void move_knight(int direction) {
    knight.x += direction;
    if (knight.x < 0) knight.x = 0;
    if (knight.x >= WIDTH) knight.x = WIDTH - 1;
}

void move_dragons() {
    for (int i = 0; i < DRAGONS; i++) {
        if (dragons[i].x >= 0 && dragons[i].y < HEIGHT) {
            dragons[i].y++;
            if (dragons[i].y >= HEIGHT) {
                printf("A dragon has escaped the kingdom!\n");
                exit(0);
            }
        } else {
            dragons[i].x = rand() % WIDTH;
            dragons[i].y = rand() % (HEIGHT / 2);
        }
    }
}

int main() {
    knight.x = WIDTH / 2;
    knight.y = HEIGHT - 1;

    setup_dragons();
    hide_cursor();
    
    while (1) {
        draw();
        move_dragons();

        if (kbhit()) {
            char c = getchar();
            if (c == 'a') move_knight(-1);
            if (c == 'd') move_knight(1);
            if (c == ' ') shoot_arrow();
        }
        usleep(100000);  // Delay for smoother gameplay
    }

    show_cursor();
    return 0;
}