//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_ALIENS 5

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
    int active;
} Alien;

Player player;
Alien aliens[MAX_ALIENS];
int score = 0;
int gameOver = 0;

// Function to set terminal to raw mode
void init_terminal() {
    struct termios new_settings;
    tcgetattr(STDIN_FILENO, &new_settings);
    new_settings.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_settings);
}

// Function to reset terminal
void reset_terminal() {
    struct termios new_settings;
    tcgetattr(STDIN_FILENO, &new_settings);
    new_settings.c_lflag |= (ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_settings);
}

// Function to check if a character is ready to be read
int kbhit() {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~ICANON;
    newt.c_lflag &= ~ECHO;
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    int ch;
    int result;
    if ((ch = getchar()) != EOF) {
        result = 1;
        ungetc(ch, stdin);
    } else {
        result = 0;
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    return result;
}

// Function to initialize game elements
void init_game() {
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;

    for (int i = 0; i < MAX_ALIENS; i++) {
        aliens[i].x = rand() % WIDTH;
        aliens[i].y = i;
        aliens[i].active = 1;
    }
}

// Function to draw the game state
void draw_game() {
    system("clear");
    printf("Score: %d\n", score);
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == player.y && j == player.x) {
                printf("A");
            } else {
                int alien_found = 0;
                for (int k = 0; k < MAX_ALIENS; k++) {
                    if (aliens[k].active && aliens[k].y == i && aliens[k].x == j) {
                        printf("V");
                        alien_found = 1;
                        break;
                    }
                }
                if (!alien_found) {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }
}

// Function to process keyboard input
void process_input() {
    if (kbhit()) {
        char ch = getchar();
        if (ch == 'a' && player.x > 0) {
            player.x--;
        } else if (ch == 'd' && player.x < WIDTH - 1) {
            player.x++;
        } else if (ch == 'q') {
            gameOver = 1;
        }
    }
}

// Function for alien movement and collision detection
void update_game() {
    for (int i = 0; i < MAX_ALIENS; i++) {
        if (aliens[i].active) {
            if (aliens[i].y >= HEIGHT - 1) {
                gameOver = 1;  // Game Over if alien reaches bottom
            }
            aliens[i].y++;
            if (aliens[i].y == player.y && aliens[i].x == player.x) {
                gameOver = 1;  // Game Over if alien collides with player
            }
        } else {
            score++;
            aliens[i].x = rand() % WIDTH;
            aliens[i].y = 0;
            aliens[i].active = 1;
        }
    }
}

// Main game loop
int main() {
    init_terminal();
    init_game();

    while (!gameOver) {
        draw_game();
        process_input();
        update_game();
        usleep(100000); // sleep for 100ms
    }

    reset_terminal();
    printf("Game Over! Final Score: %d\n", score);
    return 0;
}