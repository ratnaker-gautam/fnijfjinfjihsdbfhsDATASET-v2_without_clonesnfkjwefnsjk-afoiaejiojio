//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_ENEMIES 5
#define BULLET_SPEED 1

typedef struct {
    int x, y;
} Entity;

Entity player;
Entity enemies[NUM_ENEMIES];
Entity bullet;
int bullet_active;
int score;
int game_over;

void initialize_game() {
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;
    bullet_active = 0;
    score = 0;
    game_over = 0;
    
    // initialize enemies
    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].x = i * (WIDTH / NUM_ENEMIES);
        enemies[i].y = 0;
    }
}

void draw() {
    // Clear the screen
    printf("\033[H\033[J");

    // Draw player
    printf("\033[%d;%dH@", player.y + 1, player.x + 1);
    
    // Draw enemies
    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (enemies[i].y >= 0) {
            printf("\033[%d;%dH#", enemies[i].y + 1, enemies[i].x + 1);
        }
    }

    // Draw bullet
    if (bullet_active) {
        printf("\033[%d;%dH|", bullet.y + 1, bullet.x + 1);
    }

    printf("\033[%d;1HScore: %d", HEIGHT + 2, score);
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);
    
    int ch = getchar();
    
    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);
    
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void update() {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].y++;
        if (enemies[i].y >= HEIGHT) {
            game_over = 1; // Game over if enemy reaches bottom
        }
    }

    // Update bullet position
    if (bullet_active) {
        bullet.y -= BULLET_SPEED;
        if (bullet.y < 0) {
            bullet_active = 0; // deactivate bullet if it goes off-screen
        }

        // Check for collision with enemies
        for (int i = 0; i < NUM_ENEMIES; i++) {
            if (enemies[i].y == bullet.y && enemies[i].x == bullet.x) {
                enemies[i].y = -1; // remove enemy
                bullet_active = 0;
                score += 10;
            }
        }
    }
}

void process_input() {
    if (kbhit()) {
        char c = getchar();
        if (c == 'a' && player.x > 0) {
            player.x--;
        } else if (c == 'd' && player.x < WIDTH - 1) {
            player.x++;
        } else if (c == ' ') {
            if (!bullet_active) { // Fire bullet
                bullet.x = player.x;
                bullet.y = player.y - 1;
                bullet_active = 1;
            }
        }
    }
}

int main() {
    initialize_game();
    
    // Main game loop
    while (!game_over) {
        draw();
        process_input();
        update();
        usleep(100000); // Sleep for 100ms
    }

    printf("\033[%d;1HGame Over! Final Score: %d\n", HEIGHT + 3, score);
    return 0;
}