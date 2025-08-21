//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define ALIEN_ROWS 3
#define ALIEN_COLS 10
#define PLAYER_POSITION (HEIGHT - 1)

char screen[HEIGHT][WIDTH];
int player_pos = WIDTH / 2;
int aliens[ALIEN_ROWS][ALIEN_COLS];
int bullet_pos = -1;
int bullet_active = 0;

void initialize_game() {
    // Initialize aliens
    for (int i = 0; i < ALIEN_ROWS; i++) {
        for (int j = 0; j < ALIEN_COLS; j++) {
            aliens[i][j] = 1; // alive
        }
    }
}

void clear_screen() {
    printf("\033[H\033[J");
}

void draw_screen() {
    clear_screen();
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == player_pos && y == PLAYER_POSITION) {
                printf("A"); // Player
            } else if (y == bullet_pos) {
                printf("|"); // Bullet
            } else if (aliens[y / 2][x / 4] && y < HEIGHT / 2) {
                printf("M"); // Alien
            } else {
                printf(" ");
            }
        }
        printf("\n");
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
    int c = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    
    if(c != EOF) {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

void update_bullet() {
    if (bullet_active) {
        bullet_pos--;
        if (bullet_pos < 0) {
            bullet_active = 0;
        }
    }
    
    // Check for collision
    for (int i = 0; i < ALIEN_ROWS; i++) {
        for (int j = 0; j < ALIEN_COLS; j++) {
            if (aliens[i][j] && bullet_pos == (i * 2)) {
                aliens[i][j] = 0; // Alien is hit
                bullet_active = 0; // Deactivate bullet
                break;
            }
        }
    }
}

int main() {
    initialize_game();
    char input;

    while (1) {
        draw_screen();

        update_bullet();

        if (kbhit()) {
            input = getchar();
            if (input == 'a' && player_pos > 0) {
                player_pos--;
            } else if (input == 'd' && player_pos < WIDTH - 1) {
                player_pos++;
            } else if (input == ' ') {
                if (!bullet_active) {
                    bullet_pos = PLAYER_POSITION - 1;
                    bullet_active = 1;
                }
            } else if (input == 'q') {
                break; // Quit game
            }
        }

        usleep(100000); // Control game speed
    }

    printf("Game Over!\n");
    return 0;
}