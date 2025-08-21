//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>
#include <time.h>

#define WIDTH 30
#define HEIGHT 20
#define NUM_ALIENS 5

// Define the game structures
typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
    int active;
} Alien;

typedef struct {
    int x, y;
    int active;
} Bullet;

// Function to configure terminal for non-blocking input
void configure_terminal() {
    struct termios new_settings;
    tcgetattr(STDIN_FILENO, &new_settings);
    new_settings.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_settings);
}

// Function to reset terminal to original settings
void reset_terminal(struct termios original) {
    tcsetattr(STDIN_FILENO, TCSANOW, &original);
}

// Function to check for keyboard input
int kbhit() {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int answer;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    answer = read(STDIN_FILENO, &ch, 1);
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    
    return (answer == 1) ? ch : 0;
}

void draw(Player player, Alien aliens[], Bullet bullets[], int num_aliens, int num_bullets) {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == player.y && j == player.x) {
                printf("A"); // Player
            } else {
                int found = 0;
                for (int k = 0; k < num_aliens; k++) {
                    if (aliens[k].active && i == aliens[k].y && j == aliens[k].x) {
                        printf("V"); // Alien
                        found = 1;
                        break;
                    }
                }
                if (found) {
                    continue;
                }
                found = 0;
                for (int k = 0; k < num_bullets; k++) {
                    if (bullets[k].active && i == bullets[k].y && j == bullets[k].x) {
                        printf("|"); // Bullet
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
}

void move_aliens(Alien aliens[], int num_aliens) {
    for (int i = 0; i < num_aliens; i++) {
        if (aliens[i].active) {
            aliens[i].y++;
            if (aliens[i].y >= HEIGHT) {
                aliens[i].active = 0; // Alien goes off screen
            }
        }
    }
}

void move_bullets(Bullet bullets[], int num_bullets) {
    for (int i = 0; i < num_bullets; i++) {
        if (bullets[i].active) {
            bullets[i].y--;
            if (bullets[i].y < 0) {
                bullets[i].active = 0; // Bullet goes off screen
            }
        }
    }
}

void handle_collisions(Bullet bullets[], int num_bullets, Alien aliens[], int num_aliens) {
    for (int i = 0; i < num_bullets; i++) {
        if (bullets[i].active) {
            for (int j = 0; j < num_aliens; j++) {
                if (aliens[j].active && bullets[i].x == aliens[j].x && bullets[i].y == aliens[j].y) {
                    bullets[i].active = 0; // Deactivate bullet
                    aliens[j].active = 0; // Deactivate alien
                }
            }
        }
    }
}

int main() {
    struct termios original;
    tcgetattr(STDIN_FILENO, &original);
    configure_terminal();
    
    Player player = {WIDTH / 2, HEIGHT - 1};
    Alien aliens[NUM_ALIENS];
    Bullet bullets[NUM_ALIENS * 2]; // Allow some redundancy
    int bullet_count = 0;

    // Initialize aliens
    for (int i = 0; i < NUM_ALIENS; i++) {
        aliens[i].x = rand() % WIDTH;
        aliens[i].y = i;
        aliens[i].active = 1;
    }

    while (1) {
        draw(player, aliens, bullets, NUM_ALIENS, bullet_count);
        move_aliens(aliens, NUM_ALIENS);
        move_bullets(bullets, bullet_count);
        handle_collisions(bullets, bullet_count, aliens, NUM_ALIENS);
        
        usleep(50000); // Control frame rate
        
        int input = kbhit();
        if (input) {
            if (input == 'a' && player.x > 0) player.x--; // Move left
            if (input == 'd' && player.x < WIDTH - 1) player.x++; // Move right
            if (input == ' ') { // Shoot bullet
                if (bullet_count < NUM_ALIENS * 2) {
                    bullets[bullet_count].x = player.x;
                    bullets[bullet_count].y = player.y - 1;
                    bullets[bullet_count].active = 1;
                    bullet_count++;
                }
            }
            if (input == 'q') break; // Quit the game
        }
    }

    reset_terminal(original);
    return 0;
}