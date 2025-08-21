//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <signal.h>

#define WIDTH 40
#define HEIGHT 20
#define MAX_ENEMIES 5

// Structure for the player
typedef struct {
    int x, y;
} Player;

// Structure for the bullet
typedef struct {
    int x, y;
    int active;
} Bullet;

// Structure for enemies
typedef struct {
    int x, y;
    int active;
} Enemy;

// Global variables
Player player;
Bullet bullet;
Enemy enemies[MAX_ENEMIES];
int score = 0;

// Function prototypes
void init_game();
void draw();
void input();
void logic();
void reset_game();
int kbhit();
void cleanup();

int main() {
    init_game();
    
    while (1) {
        draw();
        input();
        logic();
        usleep(200000);  // Speed of game updates
    }
    
    cleanup();
    return 0;
}

void init_game() {
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;
    bullet.active = 0;

    for (int i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].x = rand() % WIDTH;
        enemies[i].y = rand() % (HEIGHT / 2);
        enemies[i].active = 1;
    }

    // Set terminal to raw mode
    struct termios new_settings;
    tcgetattr(0, &new_settings);
    new_settings.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &new_settings);

    signal(SIGINT, cleanup); // Allow graceful exit on Ctrl+C
}

void draw() {
    system("clear"); // Clear the screen

    // Draw the player
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == player.y && j == player.x) {
                printf("A"); // Player character
            } else if (bullet.active && i == bullet.y && j == bullet.x) {
                printf("^"); // Bullet character
            } else {
                int enemy_found = 0;
                for (int k = 0; k < MAX_ENEMIES; k++) {
                    if (enemies[k].active && enemies[k].x == j && enemies[k].y == i) {
                        printf("X"); // Enemy character
                        enemy_found = 1;
                        break;
                    }
                }
                if (!enemy_found) {
                    printf(" "); // Empty space
                }
            }
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

void input() {
    if (kbhit()) {
        char ch = getchar();
        if (ch == 'a' && player.x > 0) {
            player.x--; // Move left
        } else if (ch == 'd' && player.x < WIDTH - 1) {
            player.x++; // Move right
        } else if (ch == ' ') {
            if (!bullet.active) {
                bullet.x = player.x;
                bullet.y = player.y - 1;
                bullet.active = 1; // Fire bullet
            }
        } else if (ch == 'q') {
            cleanup();
            exit(0); // Exit game
        }
    }
}

void logic() {
    // Bullet movement
    if (bullet.active) {
        if (bullet.y > 0) {
            bullet.y--; // Move bullet up
        } else {
            bullet.active = 0; // Deactivate bullet
        }
    }

    // Check for collisions
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (enemies[i].active && enemies[i].y == bullet.y && enemies[i].x == bullet.x) {
            enemies[i].active = 0; // Hit enemy
            bullet.active = 0; // Deactivate bullet
            score += 100; // Increase score
        }
    }

    // Respawn enemies
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (!enemies[i].active) {
            enemies[i].x = rand() % WIDTH;
            enemies[i].y = rand() % (HEIGHT / 2);
            enemies[i].active = 1; // Activate enemy
        }
    }
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int created = 0;

    // Save old terminal settings
    tcgetattr(0, &oldt);
    newt = oldt; 
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);
    
    if (read(0, &ch, 1) == 1) {
        ungetc(ch, stdin);
        created = 1;
    }

    // Restore old terminal settings
    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);
    
    return created;
}

void cleanup() {
    // Reset terminal to normal
    struct termios old_settings;
    tcgetattr(0, &old_settings);
    old_settings.c_lflag |= (ICANON | ECHO);
    tcsetattr(0, TCSANOW, &old_settings);
    
    exit(0);
}