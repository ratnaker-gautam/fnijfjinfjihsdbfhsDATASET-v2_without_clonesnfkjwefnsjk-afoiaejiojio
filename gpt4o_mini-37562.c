//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 30
#define HEIGHT 20
#define ALIEN_ROWS 3
#define ALIEN_COLUMNS 6

char screen[HEIGHT][WIDTH];
int spaceship_pos = WIDTH / 2;
int alien_positions[ALIEN_ROWS][ALIEN_COLUMNS];
int game_over = 0;

void setup() {
    // Initialize alien positions
    for (int i = 0; i < ALIEN_ROWS; i++) {
        for (int j = 0; j < ALIEN_COLUMNS; j++) {
            alien_positions[i][j] = 1;
        }
    }
}

void draw() {
    // Clear screen
    printf("\033[H\033[J");
    
    // Draw spaceship
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == HEIGHT - 1 && j == spaceship_pos) {
                printf("^");
            } else if (alien_positions[i / 3][j / 5] == 1 && i < HEIGHT - 3 && j % 5 == 0) {
                printf("A");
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
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void update_game() {
    for (int row = ALIEN_ROWS - 1; row >= 0; row--) {
        for (int col = 0; col < ALIEN_COLUMNS; col++) {
            if (alien_positions[row][col] == 1) {
                // Check if aliens reached the spaceship
                if (row == ALIEN_ROWS - 1) {
                    game_over = 1;
                }
                if (col == spaceship_pos / 5) {
                    game_over = 1;
                }
            }
        }
    }
}

void clean_exit() {
    printf("\nGame Over!\n");
    exit(0);
}

int main() {
    setup();
    
    while (!game_over) {
        draw();
        update_game();
        
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a' && spaceship_pos > 0) {
                spaceship_pos--;
            } else if (ch == 'd' && spaceship_pos < WIDTH - 1) {
                spaceship_pos++;
            } else if (ch == 'q') {
                clean_exit();
            }
        }
        usleep(100000);
    }
    
    clean_exit();
    return 0;
}