//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_ENEMIES 5

char grid[HEIGHT][WIDTH];
int player_x;
int enemies[MAX_ENEMIES][2]; // x, y positions of enemies
int score = 0;
int game_over = 0;

void setup();
void draw();
void input();
int kbhit();
void logic();
void spawn_enemy();

int main() {
    setup();

    while (!game_over) {
        draw();
        input();
        logic();
        usleep(200000); // slight delay
    }

    printf("Game Over! Your Score: %d\n", score);
    return 0;
}

void setup() {
    player_x = WIDTH / 2;
    memset(grid, ' ', sizeof(grid));

    for (int i = 0; i < MAX_ENEMIES; i++) {
        spawn_enemy();
    }
}

void draw() {
    system("clear");
    grid[HEIGHT-1][player_x] = '^'; // Player ship

    for (int i = 0; i < MAX_ENEMIES; i++) {
        int enemy_x = enemies[i][0];
        int enemy_y = enemies[i][1];
        if (enemy_y >= 0 && enemy_y < HEIGHT) {
            grid[enemy_y][enemy_x] = 'V'; // Enemy
        }
    }

    printf("Score: %d\n", score);
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(grid[i][j]);
        }
        putchar('\n');
    }
    memset(grid, ' ', sizeof(grid)); // reset grid
}

void input() {
    if (kbhit()) {
        char c = getchar();
        if (c == 'a' && player_x > 0) player_x--;
        if (c == 'd' && player_x < WIDTH - 1) player_x++;
        if (c == 'q') game_over = 1; // Quit game
        
        // Additional control for shooting functionality
        if (c == ' ') {
            for (int i = 0; i < MAX_ENEMIES; i++) {
                if (enemies[i][1] == HEIGHT - 2 && enemies[i][0] == player_x) {
                    enemies[i][1] = -1; // Remove enemy
                    score += 10; // Increment score
                }
            }
        }
    }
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

void logic() {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (enemies[i][1] != -1) {
            enemies[i][1]++; // Move enemy down
            if (enemies[i][1] >= HEIGHT) {
                game_over = 1; // If enemy reaches bottom, game over
            }
        }
    }
}

void spawn_enemy() {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (enemies[i][1] == -1) {
            enemies[i][0] = rand() % WIDTH;
            enemies[i][1] = 0;
            break;
        }
    }
}