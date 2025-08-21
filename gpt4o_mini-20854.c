//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <math.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_ENEMIES 10

char screen[HEIGHT][WIDTH];
int player_x;
int bullets[HEIGHT][WIDTH];
int enemies[NUM_ENEMIES][2]; // Enemies coordinates
int game_over;

void init_game() {
    player_x = WIDTH / 2;
    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i][0] = i * 3 + 1;  // Row coordinates
        enemies[i][1] = rand() % (WIDTH - 2) + 1; // Column coordinates
    }

    for (int x = 0; x < HEIGHT; x++)
        for (int y = 0; y < WIDTH; y++)
            screen[x][y] = ' ';
    
    game_over = 0;
}

void draw() {
    system("clear");
    /* Draw screen */
    for (int x = 0; x < HEIGHT; x++) {
        for (int y = 0; y < WIDTH; y++) {
            if (x == HEIGHT - 1 && y == player_x) {
                putchar('^'); // Draw player
            } else if (bullets[x][y] == 1) {
                putchar('|'); // Draw bullet
            } else {
                int enemy_drawn = 0;
                for (int i = 0; i < NUM_ENEMIES; i++) {
                    if (enemies[i][0] == x && enemies[i][1] == y) {
                        putchar('X'); // Draw enemy
                        enemy_drawn = 1;
                    }
                }
                if (!enemy_drawn) {
                    putchar(screen[x][y]);
                }
            }
        }
        putchar('\n');
    }

    if (game_over) {
        printf("Game Over! You got hit by an enemy!\n");
        exit(0);
    }
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO); // Set canonical mode off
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

void handle_input() {
    if (kbhit()) {
        char c = getchar();
        if (c == 'a' && player_x > 0) {
            player_x--; // Move left
        }
        if (c == 'd' && player_x < WIDTH - 1) {
            player_x++; // Move right
        }
        if (c == ' ') {
            bullets[HEIGHT - 2][player_x] = 1; // Shoot bullet
        }
    }
}

void update() {
    for (int x = HEIGHT - 2; x >= 0; x--) {
        for (int y = 0; y < WIDTH; y++) {
            if (bullets[x][y] == 1) {
                bullets[x][y] = 0; // Reset bullet
                if (x - 1 >= 0) {
                    bullets[x - 1][y] = 1; // Move bullet up
                }
            }
        }
    }

    // Check for collisions
    for (int x = HEIGHT - 2; x >= 0; x--) {
        for (int y = 0; y < WIDTH; y++) {
            if (bullets[x][y] == 1) {
                for (int i = 0; i < NUM_ENEMIES; i++) {
                    if (enemies[i][0] == x && enemies[i][1] == y) {
                        enemies[i][0] = -1; // Mark enemy as hit
                        bullets[x][y] = 0; // Remove bullet
                    }
                }
            }
        }
    }

    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (enemies[i][0] != -1 && enemies[i][0] == HEIGHT - 1) {
            game_over = 1; // Enemy reached the player
        }
    }
}

void run_game() {
    init_game();

    while (!game_over) {
        draw();
        handle_input();
        update();
        usleep(100000); // Sleep for a brief amount of time
    }
}

int main() {
    run_game();
    return 0;
}