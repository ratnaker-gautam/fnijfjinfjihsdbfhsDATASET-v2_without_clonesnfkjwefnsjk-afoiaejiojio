//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_ENEMIES 5

char screen[HEIGHT][WIDTH];
int player_pos = WIDTH / 2;

struct Alien {
    int x;
    int y;
};

struct Alien aliens[NUM_ENEMIES];

void setup() {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        aliens[i].x = i * 7 + 1;
        aliens[i].y = 1;
    }
}

void clear_screen() {
    printf("\033[H\033[J");
}

void draw_screen() {
    clear_screen();
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == HEIGHT - 1 && x == player_pos) {
                printf(" A ");
            } else {
                int alien_found = 0;
                for (int i = 0; i < NUM_ENEMIES; i++) {
                    if (aliens[i].x == x && aliens[i].y == y) {
                        printf(" 👽 ");
                        alien_found = 1;
                        break;
                    }
                }
                if (!alien_found) {
                    printf(" . ");
                }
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

    int ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }

    return 0;
}

void move_aliens() {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (aliens[i].y < HEIGHT - 1) {
            aliens[i].y++;
        } else {
            aliens[i].y = 1;
            aliens[i].x = (rand() % (WIDTH - 2)) + 1;
        }
    }
}

void game_over() {
    clear_screen();
    printf("🤖 GAME OVER! The aliens have taken over our sense of humor!\n");
    exit(0);
}

int main() {
    srand(time(NULL));
    setup();
    while (1) {
        draw_screen();
        move_aliens();

        if (kbhit()) {
            char input = getchar();
            switch (input) {
                case 'a':
                case 'A':
                    if (player_pos > 0) player_pos--;
                    break;
                case 'd':
                case 'D':
                    if (player_pos < WIDTH - 1) player_pos++;
                    break;
                case 'q':
                case 'Q':
                    game_over();
                    break;
                default:
                    break;
            }
        }

        for (int i = 0; i < NUM_ENEMIES; i++) {
            if (aliens[i].y == HEIGHT - 1 && aliens[i].x == player_pos) {
                game_over();  // Player hits an alien - game over!
            }
        }
        usleep(100000);  // Sleep for a short moment
    }
    return 0;
}