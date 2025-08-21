//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define NUM_INVADERS 5

typedef struct {
    int x;
    int y;
    int active;
} Invader;

typedef struct {
    int x;
    int y;
} Player;

Player player;
Invader invaders[NUM_INVADERS];
int score = 0;

void initialize_game() {
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;

    for (int i = 0; i < NUM_INVADERS; i++) {
        invaders[i].x = i * 2;
        invaders[i].y = 0;
        invaders[i].active = 1;
    }
}

void draw() {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == player.x && y == player.y) {
                printf("A");
            } else {
                int invader_found = 0;
                for (int i = 0; i < NUM_INVADERS; i++) {
                    if (invaders[i].active && invaders[i].x == x && invaders[i].y == y) {
                        printf("V");
                        invader_found = 1;
                    }
                }
                if (!invader_found) {
                    printf(".");
                }
            }
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int r;

    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);

    r = read(0, &ch, 1);
    
    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);

    if(r == 1) {
        return ch;
    }

    return 0;
}

void update_invaders() {
    for (int i = 0; i < NUM_INVADERS; i++) {
        if (invaders[i].active) {
            invaders[i].y++;
            if (invaders[i].y >= HEIGHT) {
                invaders[i].active = 0; // Invader goes beyond bottom
            }
        }
    }
}

void check_collisions(int bullet_position) {
    for (int i = 0; i < NUM_INVADERS; i++) {
        if (invaders[i].active && invaders[i].x == bullet_position && invaders[i].y == player.y) {
            invaders[i].active = 0;
            score++;
        }
    }
}

int main() {
    initialize_game();
    printf("Welcome to Simple Space Invaders!\n");
    printf("Press 'a' to move left, 'd' to move right, 's' to shoot, and 'q' to quit.\n");

    while (1) {
        draw();
        usleep(200000); // Sleep for a bit to control the frame rate

        update_invaders();

        if (kbhit()) {
            int ch = kbhit();
            if (ch == 'a' && player.x > 0) {
                player.x--;
            } else if (ch == 'd' && player.x < WIDTH - 1) {
                player.x++;
            } else if (ch == 's') {
                check_collisions(player.x);
            } else if (ch == 'q') {
                break; // Quit the game
            }
        }
    }

    printf("Game Over! Your final score: %d\n", score);
    return 0;
}