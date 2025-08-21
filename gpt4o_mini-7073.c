//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 15
#define NUM_ENEMIES 5

typedef struct {
    int x, y; // Position
} Entity;

Entity player;
Entity enemies[NUM_ENEMIES];
int score = 0;
int game_over = 0;

void setup() {
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;

    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].x = i * 3;
        enemies[i].y = 0;
    }
}

void clear_screen() {
    printf("\033[H\033[J");
}

void draw() {
    clear_screen();
    
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == player.x && y == player.y) {
                printf("P");
            } else {
                int enemy_found = 0;
                for (int i = 0; i < NUM_ENEMIES; i++) {
                    if (x == enemies[i].x && y == enemies[i].y) {
                        printf("E");
                        enemy_found = 1;
                        break;
                    }
                }
                if (!enemy_found) {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

int kbhit() {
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

void update() {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].y++;
        if (enemies[i].y >= HEIGHT) {
            game_over = 1;
        }
    }
}

void shoot() {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (enemies[i].y == player.y - 1 && enemies[i].x == player.x) {
            score++;
            enemies[i].y = HEIGHT; // Remove enemy by moving off-screen
            enemies[i].x = -1; // Prevent drawing
        }
    }
}

void control_player(char input) {
    if (input == 'a' && player.x > 0) {
        player.x--;
    } else if (input == 'd' && player.x < WIDTH - 1) {
        player.x++;
    } else if (input == ' ') {
        shoot();
    }
}

int main() {
    setup();
    
    while (!game_over) {
        draw();
        usleep(200000); // Control the game speed
        
        if (kbhit()) {
            char input = getchar();
            control_player(input);
        }
        
        update();
    }
    
    draw();
    printf("Game Over! Final Score: %d\n", score);
    return 0;
}