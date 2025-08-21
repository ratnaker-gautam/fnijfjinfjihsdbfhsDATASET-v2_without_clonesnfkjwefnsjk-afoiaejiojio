//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <signal.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_INVADERS 5

char screen[HEIGHT][WIDTH];
int player_pos = WIDTH / 2;
int invaders[NUM_INVADERS][2]; // Each invader has x, y position
int bullet_x = -1, bullet_y = -1;

void init_game() {
    for (int i = 0; i < NUM_INVADERS; i++) {
        invaders[i][0] = i * 7 + 1; // X position
        invaders[i][1] = 1; // Y position
    }
}

void draw_screen() {
    system("clear"); // Clear the screen
    // Draw the player
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == HEIGHT - 1 && j == player_pos) {
                printf("A"); // Player
            } else if (bullet_y == i && bullet_x == j) {
                printf("|"); // Bullet
            } else {
                int invader_found = 0;
                for (int k = 0; k < NUM_INVADERS; k++) {
                    if (invaders[k][0] == j && invaders[k][1] == i) {
                        printf("V"); // Invader
                        invader_found = 1;
                        break;
                    }
                }
                if (!invader_found) {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }
}

void move_bullet() {
    if (bullet_y > 0) {
        bullet_y--;
    }
}

void check_collision() {
    for (int i = 0; i < NUM_INVADERS; i++) {
        if (invaders[i][0] == bullet_x && invaders[i][1] == bullet_y) {
            // Hit an invader
            invaders[i][1] = -1; // Move the invader off the screen
            bullet_x = -1; // Reset bullet
            bullet_y = -1;
            break;
        }
    }
}

void move_invaders() {
    for (int i = 0; i < NUM_INVADERS; i++) {
        if (invaders[i][1] != -1) {
            invaders[i][1]++; // Move down
            if (invaders[i][1] >= HEIGHT) {
                // Game over condition
                printf("Game Over! An invader reached the bottom.\n");
                exit(0);
            }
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

int getch() {
    int ch = getchar();
    return ch;
}

void game_loop() {
    while (1) {
        draw_screen();
        move_bullet();
        check_collision();
        move_invaders();
        if (kbhit()) {
            int ch = getch();
            if (ch == 'a' && player_pos > 0) {
                player_pos--; // Move left
            } 
            else if (ch == 'd' && player_pos < WIDTH - 1) {
                player_pos++; // Move right
            } 
            else if (ch == ' ') {
                if (bullet_y == -1) { // If no bullet on the screen
                    bullet_x = player_pos;
                    bullet_y = HEIGHT - 2; // Start bullet just above the player
                }
            }
        }
        usleep(100000); // Control the speed of the game
    }
}

int main() {
    init_game();
    game_loop();
    return 0;
}