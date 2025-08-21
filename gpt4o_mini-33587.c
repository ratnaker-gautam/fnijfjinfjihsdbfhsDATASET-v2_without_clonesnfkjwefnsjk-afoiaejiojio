//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 30
#define HEIGHT 20
#define INVADERS_ROWS 3
#define INVADERS_COLS 10

char screen[HEIGHT][WIDTH + 1];  // screen buffer
int player_pos = WIDTH / 2;       // player starting position

// function to get character input without waiting for Enter
int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int res;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    res = read(STDIN_FILENO, &ch, 1);

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if (res == -1) return 0;
    else {
        ungetc(ch, stdin);
        return 1;
    }
}

// draw the player and invaders
void draw() {
    // Clear screen
    printf("\033[H\033[J");
    for (int i = 0; i < HEIGHT; i++) {
        memset(screen[i], ' ', WIDTH);
        screen[i][WIDTH] = '\0';
    }
    
    // Draw player
    screen[HEIGHT - 1][player_pos] = '^';

    // Draw invaders
    for (int i = 0; i < INVADERS_ROWS; i++) {
        for (int j = 0; j < INVADERS_COLS; j++) {
            if ((i + j) % 2 == 0) {
                screen[i][j] = '*';
            }
        }
    }

    // Print the screen
    for (int i = 0; i < HEIGHT; i++) {
        printf("%s\n", screen[i]);
    }
    printf("Controls: A (left), D (right), Q (quit)\n");
}

// game loop
void game_loop() {
    char command = 0;
    while (1) {
        draw();
        usleep(30000);
        
        // Check for input
        if (kbhit()) {
            command = getchar();
            if (command == 'a' || command == 'A') {
                if (player_pos > 0) player_pos--;
            } else if (command == 'd' || command == 'D') {
                if (player_pos < WIDTH - 1) player_pos++;
            } else if (command == 'q' || command == 'Q') {
                break;
            }
        }
    }
}

int main() {
    printf("Welcome to Cyber Invaders!\n");
    printf("The city skyline is under attack!\n");
    printf("Defend it against the invaders!\n\n");
    game_loop();
    printf("Game Over! Thanks for playing!\n");
    return 0;
}