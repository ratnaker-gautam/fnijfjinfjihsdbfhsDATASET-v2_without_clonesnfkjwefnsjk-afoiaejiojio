//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <signal.h>

#define WIDTH 20
#define HEIGHT 15
#define NUM_ALIENS 5

typedef struct {
    int x, y;
} Ship;

typedef struct {
    int x, y;
    int alive;
} Alien;

Ship player;
Alien aliens[NUM_ALIENS];
int score = 0;
int running = 1;

void init_game() {
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;

    for (int i = 0; i < NUM_ALIENS; i++) {
        aliens[i].x = i * 2;
        aliens[i].y = 0;
        aliens[i].alive = 1;
    }
}

void draw() {
    system("clear");
    // Draw the player
    for (int i = 0; i < WIDTH; i++) {
        if (i == player.x) {
            printf("A");
        } else {
            printf("-");
        }
    }
    printf("\n");

    // Draw the aliens
    for (int y = 0; y < HEIGHT - 1; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int found = 0;
            for (int i = 0; i < NUM_ALIENS; i++) {
                if (aliens[i].x == x && aliens[i].y == y) {
                    printf("V");
                    found = 1;
                    break;
                }
            }
            if (!found) {
                printf(" ");
            }
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

int kbhit() {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    if (ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void update() {
    for (int i = 0; i < NUM_ALIENS; i++) {
        if (aliens[i].alive) {
            aliens[i].y++;
            if (aliens[i].y >= HEIGHT) {
                running = 0; // Game over if any alien reaches the bottom
            }
        }
    }
}

void shoot() {
    for (int i = 0; i < NUM_ALIENS; i++) {
        if (aliens[i].alive && aliens[i].y == HEIGHT - 1) {
            aliens[i].alive = 0; // Alien is hit
            score++;
        }
    }
}

void handle_input() {
    if (kbhit()) {
        char c = getchar();
        switch (c) {
            case 'a':
                if (player.x > 0) player.x--; // Move left
                break;
            case 'd':
                if (player.x < WIDTH - 1) player.x++; // Move right
                break;
            case ' ':
                shoot(); // Shoot
                break;
            case 'q':
                running = 0; // Quit game
                break;
            default:
                break;
        }
    }
}

void sigint_handler(int sig) {
    running = 0; // Graceful exit on interrupt
}

int main() {
    signal(SIGINT, sigint_handler);
    init_game();

    while (running) {
        draw();
        handle_input();
        update();
        usleep(100000); // Sleep for 100ms
    }

    printf("Game Over! Final Score: %d\n", score);
    return 0;
}