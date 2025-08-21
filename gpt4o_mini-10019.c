//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define MAX_ENEMIES 5

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
} Enemy;

Player player;
Enemy enemies[MAX_ENEMIES];
int enemyCount = 0;
int score = 0;

void setup();
void draw();
void input();
void update();
int kbhit();
void gameOver();

int main() {
    setup();
    while (1) {
        draw();
        input();
        update();
        usleep(50000);  // Sleep for 50 milliseconds
    }
    return 0;
}

void setup() {
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;
    enemyCount = 3; // Start with 3 enemies
    for (int i = 0; i < enemyCount; i++) {
        enemies[i].x = rand() % WIDTH;
        enemies[i].y = i; // Place enemies in first few rows
    }
}

void draw() {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == player.x && y == player.y) {
                printf("A"); // Player character
            } else {
                int found = 0;
                for (int i = 0; i < enemyCount; i++) {
                    if (enemies[i].x == x && enemies[i].y == y) {
                        printf("V"); // Enemy character
                        found = 1;
                        break;
                    }
                }
                if (!found) {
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
        } else if (ch == 'q') {
            exit(0); // Quit game
        }
    }
}

void update() {
    // Move enemies down the screen
    for (int i = 0; i < enemyCount; i++) {
        enemies[i].y++;
        if (enemies[i].y >= HEIGHT) {
            gameOver(); // Game over if an enemy reaches the bottom
        }
    }
}

// Function to check for keyboard hit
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

void gameOver() {
    printf("Game Over! Your score: %d\n", score);
    exit(0);
}