//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 30
#define HEIGHT 20
#define MAX_ENEMIES 5

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    char symbol;
} Knight;

typedef struct {
    Position pos[MAX_ENEMIES];
    char symbol;
    int count;
} Dragon;

void initGame(Knight *knight, Dragon *dragon) {
    knight->pos.x = WIDTH / 2;
    knight->pos.y = HEIGHT - 1;
    knight->symbol = 'K';

    dragon->count = MAX_ENEMIES;
    dragon->symbol = 'D';
    for (int i = 0; i < MAX_ENEMIES; i++) {
        dragon->pos[i].x = i * (WIDTH / MAX_ENEMIES) + 1;
        dragon->pos[i].y = 0;
    }
}

void drawGame(Knight *knight, Dragon *dragon) {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == knight->pos.y && j == knight->pos.x) {
                printf("%c", knight->symbol);
            } else {
                int isDragon = 0;
                for (int k = 0; k < dragon->count; k++) {
                    if (i == dragon->pos[k].y && j == dragon->pos[k].x) {
                        printf("%c", dragon->symbol);
                        isDragon = 1;
                        break;
                    }
                }
                if (!isDragon) {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }
}

char getch() {
    char buf = 0;
    struct termios old = {0};
    if (tcgetattr(0, &old) < 0)
        perror ("tcsetattr");
    old.c_lflag &= ~ICANON;
    old.c_lflag &= ~ECHO;
    tcsetattr(0, TCSANOW, &old);
    if (read(0, &buf, 1) < 0)
        perror ("read()");
    old.c_lflag |= ICANON;
    old.c_lflag |= ECHO;
    tcsetattr(0, TCSANOW, &old);
    return (buf);
}

int main() {
    Knight knight;
    Dragon dragon;
    initGame(&knight, &dragon);

    while (1) {
        drawGame(&knight, &dragon);
        char input = getch();
        if (input == 'a' && knight.pos.x > 0) {
            knight.pos.x--;
        } else if (input == 'd' && knight.pos.x < WIDTH - 1) {
            knight.pos.x++;
        } else if (input == 'q') {
            break; // Quit game
        }

        // Move dragons down
        for (int i = 0; i < dragon.count; i++) {
            dragon.pos[i].y++;
            if (dragon.pos[i].y >= HEIGHT) {
                dragon.pos[i].y = 0;  // Reset position for simplicity
                dragon.pos[i].x = rand() % (WIDTH - 1);
            }
        }
    }

    return 0;
}