//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define SCREEN_WIDTH 30
#define SCREEN_HEIGHT 20
#define INVADERS_ROWS 3
#define INVADERS_COLS 10

char screen[SCREEN_HEIGHT][SCREEN_WIDTH + 1];
int player_pos = SCREEN_WIDTH / 2;
int invaders[INVADERS_ROWS][INVADERS_COLS];

void initialize_invaders() {
    for (int i = 0; i < INVADERS_ROWS; i++) {
        for (int j = 0; j < INVADERS_COLS; j++) {
            invaders[i][j] = 1; // Invaders exist
        }
    }
}

void clear_screen() {
    printf("\033[H\033[J");
}

void draw_screen() {
    clear_screen();
    for (int i = 0; i < SCREEN_HEIGHT; i++) {
        for (int j = 0; j < SCREEN_WIDTH; j++) {
            if (i == SCREEN_HEIGHT - 1 && j == player_pos) {
                printf("A"); // Player representation
            } else if (invaders[i / 3][j / 3] == 1) {
                printf("^"); // Invader representation
            } else {
                printf(" "); // Empty space
            }
        }
        printf("\n");
    }
    printf("Use A (left) and D (right) to move. Press Q to quit.\n");
}

int kbhit(void) {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void update_player_position(char input) {
    if (input == 'a' || input == 'A') {
        if (player_pos > 0) {
            player_pos--; // Move left
        }
    } else if (input == 'd' || input == 'D') {
        if (player_pos < SCREEN_WIDTH - 1) {
            player_pos++; // Move right
        }
    }
}

void game_loop() {
    initialize_invaders();
    while (1) {
        draw_screen();
        if (kbhit()) {
            char input = getchar();
            if (input == 'q' || input == 'Q') {
                break; // Exit game
            }
            update_player_position(input);
        }
        usleep(100000); // Control the game speed
    }
}

int main() {
    printf("Welcome to the Space Invaders Clone!\n");
    printf("Press any key to start...\n");
    getchar(); // Wait for user input
    game_loop();
    printf("Thank you for playing! Goodbye!\n");
    return 0;
}