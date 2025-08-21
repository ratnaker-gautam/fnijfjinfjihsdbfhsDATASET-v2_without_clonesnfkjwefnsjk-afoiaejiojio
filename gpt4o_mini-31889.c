//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <stdbool.h>

#define WIDTH 30
#define HEIGHT 20
#define NUM_ALIENS 5

// Function for getting character input without hitting enter
char getch() {
    struct termios oldt, newt;
    char ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

// Define the player and alien structures
typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
    bool alive;
} Alien;

// Clear the console
void clear_screen() {
    printf("\033[H\033[J");
}

// Draw the game state
void draw(Player player, Alien aliens[], int alien_count) {
    clear_screen();
    for (int i = 0; i < WIDTH + 2; i++) {
        printf("#");
    }
    printf("\n");
    
    for (int y = 0; y < HEIGHT; y++) {
        printf("#");
        for (int x = 0; x < WIDTH; x++) {
            bool printed = false;
            if (x == player.x && y == player.y) {
                printf("A");
                printed = true;
            }
            for (int i = 0; i < alien_count; i++) {
                if (aliens[i].alive && aliens[i].x == x && aliens[i].y == y) {
                    printf("V");
                    printed = true;
                    break;
                }
            }
            if (!printed) {
                printf(" ");
            }
        }
        printf("#\n");
    }

    for (int i = 0; i < WIDTH + 2; i++) {
        printf("#");
    }
    printf("\nControls: (A) Left (D) Right (S) Shoot\n");
}

// Update the player position
void update_player(Player *player, char input) {
    if (input == 'a' && player->x > 0) {
        player->x--;
    } else if (input == 'd' && player->x < WIDTH - 1) {
        player->x++;
    }
}

// Shoot bullets from player
void shoot_bullet(Alien aliens[], int alien_count, int *score) {
    for (int i = 0; i < alien_count; i++) {
        if (aliens[i].alive) {
            aliens[i].y++;
            if (aliens[i].y >= HEIGHT) {
                aliens[i].alive = false; // Alien goes off screen
            }
        }
    }

    for (int i = 0; i < alien_count; i++) {
        if (aliens[i].alive && aliens[i].y == HEIGHT - 1) {
            *score += 1; // Scoring hit
            aliens[i].alive = false; // Alien is defeated
        }
    }
}

// Check for game over condition
bool check_game_over(Alien aliens[], int alien_count) {
    for (int i = 0; i < alien_count; i++) {
        if (aliens[i].alive && aliens[i].y == HEIGHT - 1) {
            return true; // Game Over if any alien reaches bottom row
        }
    }
    return false;
}

// Main game loop
int main() {
    Player player = {WIDTH / 2, HEIGHT - 1};
    Alien aliens[NUM_ALIENS];
    for (int i = 0; i < NUM_ALIENS; i++) {
        aliens[i].x = i * 2 + 1;
        aliens[i].y = 0;
        aliens[i].alive = true;
    }

    int score = 0;
    char input;
    bool running = true;

    while (running) {
        draw(player, aliens, NUM_ALIENS);
        input = getch();
        if (input == 's') {
            shoot_bullet(aliens, NUM_ALIENS, &score);
        } else {
            update_player(&player, input);
        }
        
        running = !check_game_over(aliens, NUM_ALIENS);
        usleep(100000); // Slow down the loop
    }

    printf("Game Over! Your score: %d\n", score);
    return 0;
}