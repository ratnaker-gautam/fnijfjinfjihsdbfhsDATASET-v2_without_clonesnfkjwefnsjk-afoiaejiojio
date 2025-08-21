//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <string.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define ALIEN_COUNT 10

char screen[HEIGHT][WIDTH + 1];
int player_pos;
int bullets[HEIGHT][WIDTH]; // Bullet positions
int alien_positions[ALIEN_COUNT][2]; // Store each alien x, y positions
int game_over = 0;

void init_screen() {
    memset(screen, ' ', sizeof(screen));
    screen[HEIGHT - 1][WIDTH - 1] = '\0'; // null-terminate the last row
}

void draw() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        printf("%s\n", screen[i]);
    }
}

void create_alien(int index) {
    alien_positions[index][0] = rand() % (WIDTH - 2);
    alien_positions[index][1] = 0; // Start from the top
}

void draw_aliens() {
    for (int i = 0; i < ALIEN_COUNT; i++) {
        if (alien_positions[i][1] < HEIGHT) {
            screen[alien_positions[i][1]][alien_positions[i][0]] = '^';
        }
    }
}

void update_aliens() {
    for (int i = 0; i < ALIEN_COUNT; i++) {
        if (alien_positions[i][1] < HEIGHT) {
            alien_positions[i][1]++;
            if (alien_positions[i][1] >= HEIGHT - 1) {
                game_over = 1;
            }
        }
    }
}

void fire_bullet() {
    for (int i = HEIGHT - 2; i > 0; i--) {
        if (bullets[i][player_pos] == 1) {
            bullets[i][player_pos] = 0; // Clear bullet position
            if (i > 0) {
                bullets[i - 1][player_pos] = 1; // Move bullet up
            }
            break;
        }
    }
}

void check_collisions() {
    for (int i = 0; i < ALIEN_COUNT; i++) {
        int alien_x = alien_positions[i][0];
        int alien_y = alien_positions[i][1];

        if (alien_y >= 0 && alien_y < HEIGHT && bullets[alien_y][alien_x] == 1) {
            // Hit
            bullets[alien_y][alien_x] = 0; // Remove bullet
            alien_positions[i][1] = HEIGHT; // Move alien out of bounds
        }
    }
}

int kbhit(void) {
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

void update_bullets() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (bullets[i][j] == 1) {
                bullets[i][j] = 0; // Clear
                if (i > 0) {
                    bullets[i - 1][j] = 1; // Move bullet up
                }
            }
        }
    }
}

int main() {
    srand(time(0));
    player_pos = WIDTH / 2; // Initial player position
    init_screen();

    // Initialize bullets
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            bullets[i][j] = 0;
        }
    }

    // Create aliens
    for (int i = 0; i < ALIEN_COUNT; i++) {
        create_alien(i);
    }

    while (!game_over) {
        init_screen();
        screen[HEIGHT - 1][player_pos] = 'V'; // Draw player
        
        // Draw bullets
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (bullets[i][j]) {
                    screen[i][j] = '|';
                }
            }
        }

        draw_aliens();
        draw();
        
        // Check for keyboard input
        if (kbhit()) {
            char c = getchar();
            if (c == 'a' && player_pos > 0) {
                player_pos--; // Move left
            }
            else if (c == 'd' && player_pos < WIDTH - 2) {
                player_pos++; // Move right
            }
            else if (c == ' ') {
                bullets[HEIGHT - 2][player_pos] = 1; // Fire bullet
            }
        }

        check_collisions();
        update_aliens();
        update_bullets();
        
        usleep(100000); // Delay for a short while
    }

    printf("Game Over!\n");
    return 0;
}