//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <signal.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_ENEMIES 5

char screen[HEIGHT][WIDTH + 1];
int player_pos = WIDTH / 2;
int enemies[MAX_ENEMIES][2];
int game_over = 0;

void setup() {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        enemies[i][0] = rand() % (WIDTH - 1);
        enemies[i][1] = rand() % 3; // Random level
    }
    screen[HEIGHT - 1][player_pos] = 'A'; // Player
}

void clear_screen() {
    printf("\033[H\033[J");
}

void draw() {
    clear_screen();
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            screen[y][x] = ' ';
        }
        screen[y][WIDTH] = '\0';
    }

    // Draw enemies
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (enemies[i][1] < HEIGHT) {
            screen[enemies[i][1]][enemies[i][0]] = 'E';
        }
    }

    // Draw player
    screen[HEIGHT - 1][player_pos] = 'A'; // Player

    for (int y = 0; y < HEIGHT; y++) {
        printf("%s\n", screen[y]);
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

    if (read(STDIN_FILENO, &ch, 1) == 1) {
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        fcntl(STDIN_FILENO, F_SETFL, oldf);
        return ch;
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    return 0;
}

void update_enemies() {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        enemies[i][1]++;
        if (enemies[i][1] >= HEIGHT) {
            enemies[i][1] = 0;
            enemies[i][0] = rand() % (WIDTH - 1);
        }
    }
}

void game_loop() {
    while (!game_over) {
        draw();
        usleep(100000); // Sleep for 100ms

        int ch = kbhit();
        if (ch) {
            if (ch == 'a' && player_pos > 0) {
                player_pos--;
            } else if (ch == 'd' && player_pos < WIDTH - 1) {
                player_pos++;
            }
            else if (ch == 'q') {
                game_over = 1; // Exit game
            }
        }

        update_enemies();

        // Check collision
        for (int i = 0; i < MAX_ENEMIES; i++) {
            if (enemies[i][1] == HEIGHT - 1 && enemies[i][0] == player_pos) {
                game_over = 1; // Collision detected
            }
        }
    }
}

int main() {
    srand(time(NULL));
    setup();
    game_loop();
    printf("Game Over!\n");
    return 0;
}