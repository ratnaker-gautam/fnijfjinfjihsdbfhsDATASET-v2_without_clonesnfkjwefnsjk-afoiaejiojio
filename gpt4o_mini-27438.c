//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 30
#define HEIGHT 20
#define ALIEN_COUNT 5
#define PLAYER_CHAR 'A'
#define ALIEN_CHAR 'V'
#define BULLET_CHAR '|'
#define EMPTY_CHAR ' '

typedef struct {
    int x;
    int y;
} Entity;

Entity player;
Entity bullets[HEIGHT];
int bullet_count = 0;
Entity aliens[ALIEN_COUNT];
int score = 0;
int game_running = 1;

void setup() {
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;

    for (int i = 0; i < ALIEN_COUNT; i++) {
        aliens[i].x = rand() % WIDTH;
        aliens[i].y = i;
    }
}

void draw() {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == player.x && y == player.y) {
                putchar(PLAYER_CHAR);
            } else {
                int printed = 0;
                for (int i = 0; i < bullet_count; i++) {
                    if (bullets[i].x == x && bullets[i].y == y) {
                        putchar(BULLET_CHAR);
                        printed = 1;
                        break;
                    }
                }
                if (printed) continue; // Skip to next character.

                printed = 0;
                for (int i = 0; i < ALIEN_COUNT; i++) {
                    if (aliens[i].x == x && aliens[i].y == y) {
                        putchar(ALIEN_CHAR);
                        printed = 1;
                        break;
                    }
                }
                if (!printed) {
                    putchar(EMPTY_CHAR);
                }
            }
        }
        putchar('\n');
    }
    printf("Score: %d\n", score);
}

void update() {
    for (int i = 0; i < bullet_count; i++) {
        bullets[i].y--;
        if (bullets[i].y < 0) {
            // Remove bullet
            for (int j = i; j < bullet_count - 1; j++) {
                bullets[j] = bullets[j + 1];
            }
            bullet_count--;
            i--;
        }
    }

    // Check for collisions with aliens
    for (int i = 0; i < bullet_count; i++) {
        for (int j = 0; j < ALIEN_COUNT; j++) {
            if (bullets[i].x == aliens[j].x && bullets[i].y == aliens[j].y) {
                // Hit
                score++;
                bullets[i].y = -1; // Mark bullet for removal
                aliens[j].x = rand() % WIDTH;
                aliens[j].y = j;
            }
        }
    }
}

struct termios orig_termios;

void disable_raw_mode() {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
}

void enable_raw_mode() {
    tcgetattr(STDIN_FILENO, &orig_termios);
    atexit(disable_raw_mode);
    struct termios raw = orig_termios;
    raw.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

int read_key() {
    int c;
    if (read(STDIN_FILENO, &c, 1) < 0) return -1;
    return c;
}

void handle_input() {
    int key = read_key();
    if (key == 'a' && player.x > 0) {
        player.x--;
    } else if (key == 'd' && player.x < WIDTH - 1) {
        player.x++;
    } else if (key == ' ') {
        if (bullet_count < HEIGHT) {
            bullets[bullet_count].x = player.x;
            bullets[bullet_count].y = player.y - 1;
            bullet_count++;
        }
    }
}

int main() {
    enable_raw_mode();
    setup();

    while (game_running) {
        draw();
        handle_input();
        update();
        usleep(100000); // Control the speed of the game loop.
    }

    return 0;
}