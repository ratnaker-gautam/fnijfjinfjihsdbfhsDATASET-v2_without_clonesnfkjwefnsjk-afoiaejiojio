//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>
#include <string.h>

#define WIDTH 30
#define HEIGHT 20
#define NUM_ENEMIES 5

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
    int alive;
} Enemy;

Player player;
Enemy enemies[NUM_ENEMIES];
int score = 0;
int game_over = 0;

// Function to set up terminal settings for non-blocking input
void setup_terminal() {
    struct termios newt;
    tcgetattr(STDIN_FILENO, &newt);
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
}

// Function to reset terminal settings
void reset_terminal() {
    struct termios newt;
    tcgetattr(STDIN_FILENO, &newt);
    newt.c_lflag |= ICANON | ECHO;
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
}

// Function to check if key was pressed
int kbhit() {
    struct termios oldt, newt;
    int ch;
    int oldf;
    
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    
    ch = getchar();
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

// Function to initialize the game
void init_game() {
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;
    
    for(int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].x = rand() % WIDTH;
        enemies[i].y = i;
        enemies[i].alive = 1;
    }
}

// Function to draw the game state
void draw() {
    system("clear");
    printf("Score: %d\n", score);

    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            if(i == player.y && j == player.x) {
                printf("^");
            } else {
                int enemy_drawn = 0;
                for(int k = 0; k < NUM_ENEMIES; k++) {
                    if(enemies[k].alive && enemies[k].y == i && enemies[k].x == j) {
                        printf("X");
                        enemy_drawn = 1;
                        break;
                    }
                }
                if(!enemy_drawn) {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }
}

// Function to update enemy positions
void update_enemies() {
    for(int i = 0; i < NUM_ENEMIES; i++) {
        if(enemies[i].alive) {
            enemies[i].y++;
            if (enemies[i].y >= HEIGHT) {
                game_over = 1; // Game over if an enemy reaches the bottom
            }
        }
    }
}

// Function to shoot a bullet
void shoot() {
    for(int i = HEIGHT - 2; i >= 0; i--) {
        for(int j = 0; j < NUM_ENEMIES; j++) {
            if(enemies[j].alive && enemies[j].x == player.x && enemies[j].y == i) {
                enemies[j].alive = 0;
                score++;
                return;
            }
        }
    }
}

// Main game loop
void game_loop() {
    while(!game_over) {
        if(kbhit()) {
            char ch = getchar();
            if(ch == 'a' && player.x > 0) player.x--;
            if(ch == 'd' && player.x < WIDTH - 1) player.x++;
            if(ch == ' ') shoot();
        }
        update_enemies();
        draw();
        usleep(100000); // Sleep for 100ms
    }
}

// Main function
int main() {
    srand(time(NULL));
    setup_terminal();
    init_game();
    game_loop();
    reset_terminal();
    
    printf("Game Over! Final Score: %d\n", score);
    return 0;
}