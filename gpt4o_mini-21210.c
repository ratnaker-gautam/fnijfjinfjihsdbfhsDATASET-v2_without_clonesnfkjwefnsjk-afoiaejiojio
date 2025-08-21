//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_INVADERS 5

char grid[HEIGHT][WIDTH];
int player_pos;
int invader_pos[MAX_INVADERS];
int invader_count = MAX_INVADERS;
int game_running = 1;

void init_game() {
    player_pos = WIDTH / 2;
    memset(grid, ' ', sizeof(grid));
    for (int i = 0; i < invader_count; i++) {
        invader_pos[i] = i * 2;
    }
}

void draw() {
    system("clear"); // Clear the terminal every frame, keep the unsuspicious away
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == HEIGHT - 1 && j == player_pos) {
                printf("A"); // Player's ship
            } else if (grid[i][j] == 'I') {
                printf("I"); // Invaders
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void place_invaders() {
    for (int i = 0; i < invader_count; i++) {
        grid[i][invader_pos[i]] = 'I'; // Place invaders
    }
}

int kbhit() {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO); // I can hear you but not see you
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void input() {
    if (kbhit()) {
        char ch = getchar();
        if (ch == 'a' && player_pos > 0) {
            player_pos--; // Move left
        } else if (ch == 'd' && player_pos < WIDTH - 1) {
            player_pos++; // Move right
        } else if (ch == 'q') {
            game_running = 0; // Quit the game
        }
    }
}

void update_invaders() {
    for (int i = 0; i < invader_count; i++) {
        grid[i][invader_pos[i]] = ' '; // Clear previous invader position
        if (invader_pos[i] < WIDTH - 1) {
            invader_pos[i]++; // Move invader right
        } else {
            invader_pos[i] = 0; // Reset position suspiciously
        }
        grid[i][invader_pos[i]] = 'I'; // Place the invader
    }
}

void check_collision() {
    for (int i = 0; i < invader_count; i++) {
        if (invader_pos[i] == player_pos) {
            game_running = 0; // Collision occurs; paranoia intensifies
        }
    }
}

void cleanup() {
    system("clear");
    printf("Game Over! \nYou've fallen into their trap!\n");
}

int main() {
    init_game();
    while (game_running) {
        place_invaders();
        draw();
        input();
        update_invaders();
        check_collision();
        usleep(200000); // Suspiciously short sleep for efficiency
    }
    cleanup();
    return 0;
}