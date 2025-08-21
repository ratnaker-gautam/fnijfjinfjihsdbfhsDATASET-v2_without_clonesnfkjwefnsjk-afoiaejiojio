//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define ALIEN_COUNT 5

char screen[HEIGHT][WIDTH];
int playerPos;
int score = 0;
int aliens[ALIEN_COUNT][2];

void clear_screen() {
    printf("\033[H\033[J");
}

void init_game() {
    // Initialize player position
    playerPos = WIDTH / 2;
    
    // Initialize aliens position
    for (int i = 0; i < ALIEN_COUNT; i++) {
        aliens[i][0] = rand() % (WIDTH - 1);
        aliens[i][1] = (rand() % HEIGHT) + 1;  // Avoid first row
    }
}

void draw() {
    clear_screen();
    
    // Draw spaceship
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == HEIGHT - 1 && j == playerPos) {
                screen[i][j] = '^';  // Player spaceship
            } else {
                screen[i][j] = ' ';
                for (int k = 0; k < ALIEN_COUNT; k++) {
                    if (aliens[k][0] == j && aliens[k][1] == i) {
                        screen[i][j] = 'V';  // Alien
                    }
                }
            }
        }
    }
    
    // Print the scoreboard
    printf("Score: %d\n\n", score);
    
    // Print the screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", screen[i][j]);
        }
        printf("\n");
    }
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~ICANON;
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    
    int c = getchar();
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    
    if(c != EOF) {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

void update_aliens() {
    for (int i = 0; i < ALIEN_COUNT; i++) {
        aliens[i][1] += 1;
        if (aliens[i][1] >= HEIGHT) {
            aliens[i][0] = rand() % (WIDTH - 1);
            aliens[i][1] = 1;  // Reset to top
        }
    }
}

void shoot() {
    // Simple shoot mechanic
    for (int i = 0; i < ALIEN_COUNT; i++) {
        if (aliens[i][0] == playerPos && aliens[i][1] == HEIGHT - 1 - 1) {
            score += 10;  // Increase score
            aliens[i][0] = rand() % (WIDTH - 1);
            aliens[i][1] = 1;  // Reset the alien
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    init_game();
    
    while (1) {
        draw();
        
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a' && playerPos > 0) {
                playerPos--;
            }
            if (ch == 'd' && playerPos < WIDTH - 1) {
                playerPos++;
            }
            if (ch == ' ') {
                shoot();
            }
            if (ch == 'q') {
                break; // Quit Game
            }
        }
        
        update_aliens();
        usleep(200000);  // Sleep for 200ms
    }
    
    printf("Thanks for playing! Your final score is: %d\n", score);
    return 0;
}