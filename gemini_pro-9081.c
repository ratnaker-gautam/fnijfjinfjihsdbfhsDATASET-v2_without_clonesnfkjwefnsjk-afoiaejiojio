//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: paranoid
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <termios.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    
    char screen[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = ' ';
        }
    }
    
    int player_x = WIDTH / 2;
    int player_y = HEIGHT - 1;
    screen[player_y][player_x] = '^';
    
    int enemy_x = 0;
    int enemy_y = 0;
    screen[enemy_y][enemy_x] = 'O';
    
    int score = 0;
    
    while (1) {
        // Handle input
        char c = getchar();
        if (c == 'a') {
            player_x = player_x > 0 ? player_x - 1 : player_x;
        } else if (c == 'd') {
            player_x = player_x < WIDTH - 1 ? player_x + 1 : player_x;
        } else if (c == ' ') {
            // Fire laser
        } else if (c == 'q') {
            break;
        }
        
        // Move enemy
        enemy_x = enemy_x < WIDTH - 1 ? enemy_x + 1 : 0;
        
        // Check for collision
        if (screen[player_y][player_x] == screen[enemy_y][enemy_x]) {
            // Game over
            break;
        }
        
        // Update screen
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                printf("%c", screen[i][j]);
            }
            printf("\n");
        }
        
        // Sleep
        usleep(100000);
    }
    
    // Restore terminal settings
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    
    return 0;
}