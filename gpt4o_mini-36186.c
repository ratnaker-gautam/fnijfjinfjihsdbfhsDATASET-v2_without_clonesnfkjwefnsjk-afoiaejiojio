//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define INVADERS 5
#define SHOTS 10

char screen[HEIGHT][WIDTH + 1];
int invader_x[INVADERS];
int invader_y[INVADERS];
int shot_y[SHOTS];
int shot_x[SHOTS];
int score = 0;
int shot_idx = 0;

void setup() {
    for (int i = 0; i < INVADERS; i++) {
        invader_x[i] = rand() % (WIDTH - 2) + 1;
        invader_y[i] = i;
    }
    for (int j = 0; j < SHOTS; j++) {
        shot_y[j] = -1; // Initialize shots as not fired
    }
}

void draw() {
    // Clear the screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = ' ';
        }
        screen[i][WIDTH] = '\0';
    }

    // Draw invaders
    for (int i = 0; i < INVADERS; i++) {
        screen[invader_y[i]][invader_x[i]] = '*';
    }

    // Draw shots
    for (int j = 0; j < SHOTS; j++) {
        if (shot_y[j] != -1) {
            screen[shot_y[j]][shot_x[j]] = '|';
        }
    }

    // Draw the player
    screen[HEIGHT - 1][WIDTH / 2] = '^';
    
    // Draw score
    printf("Score: %d\n", score);

    // Print the screen
    for (int i = 0; i < HEIGHT; i++) {
        printf("%s\n", screen[i]);
    }
}

void move_invaders() {
    for (int i = 0; i < INVADERS; i++) {
        if (invader_y[i] < HEIGHT - 1) {
            invader_y[i]++;
        } else {
            // Game over condition
            printf("Alas! The invaders have breached the wall of fair Verona! Your score was %d.\n", score);
            exit(0);
        }
    }
}

void fire_shot(int x) {
    if (shot_idx < SHOTS) {
        shot_x[shot_idx] = x;
        shot_y[shot_idx] = HEIGHT - 2; // Start the shot just above player
        shot_idx++;
    }
}

void move_shots() {
    for (int j = 0; j < shot_idx; j++) {
        if (shot_y[j] > 0) {
            shot_y[j]--;
        } else {
            shot_y[j] = -1; // Reset shot if out of bounds
        }
    }
}

void check_collisions() {
    for (int j = 0; j < shot_idx; j++) {
        if (shot_y[j] != -1) {
            for (int i = 0; i < INVADERS; i++) {
                if (shot_y[j] == invader_y[i] && shot_x[j] == invader_x[i]) {
                    score++;
                    invader_y[i] = HEIGHT; // Remove invader by moving it off the screen
                    shot_y[j] = -1; // Remove shot
                    break;
                }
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
    int c = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(c != EOF) {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

int main() {
    srand(time(0));
    setup();
    
    while (1) {
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a' && (WIDTH / 2 > 0)) {
                // Move left
                invader_x[0] = (invader_x[0] - 1 < 0) ? 0 : invader_x[0] - 1;
            }
            if (ch == 'd' && (WIDTH / 2 < WIDTH - 1)) {
                // Move right
                invader_x[0] = (invader_x[0] + 1 >= WIDTH) ? WIDTH - 1 : invader_x[0] + 1;
            }
            if (ch == ' ') {
                fire_shot(WIDTH / 2);
            }
        }

        move_invaders();
        move_shots();
        check_collisions();
        draw();
        usleep(200000); // Slow down the game
    }

    return 0;
}