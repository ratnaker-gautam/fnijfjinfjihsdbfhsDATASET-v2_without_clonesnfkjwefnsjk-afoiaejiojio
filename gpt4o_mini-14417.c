//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define ALIEN_COUNT 5

char screen[HEIGHT][WIDTH + 1];
int player_pos = WIDTH / 2;
int aliens[ALIEN_COUNT];
int game_over = 0;

// Function declarations
void draw();
void init_aliens();
void update_aliens();
void clear_screen();
int kbhit();
void handle_input();
void signal_handler(int sig);
void setup_terminal();
void reset_terminal();

// Setup terminal for raw input
void setup_terminal() {
    struct termios newt;
    tcgetattr(STDIN_FILENO, &newt);
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
}

// Reset terminal settings on exit
void reset_terminal() {
    struct termios oldt;
    tcgetattr(STDIN_FILENO, &oldt);
    oldt.c_lflag |= (ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
}

// Check if a key has been pressed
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

// Initialize alien positions
void init_aliens() {
    for(int i = 0; i < ALIEN_COUNT; i++) {
        aliens[i] = i * 2 + 2;
    }
}

// Draw the game state
void draw() {
    clear_screen();
    for(int y = 0; y < HEIGHT; y++) {
        for(int x = 0; x < WIDTH; x++) {
            screen[y][x] = ' ';
        }
    }
    
    // Draw player
    screen[HEIGHT - 1][player_pos] = '^';

    // Draw aliens
    for(int i = 0; i < ALIEN_COUNT; i++) {
        if (aliens[i] < WIDTH) {
            screen[0][aliens[i]] = 'V';
        }
    }

    // Display the screen
    for (int y = 0; y < HEIGHT; y++) {
        printf("%.*s\n", WIDTH, screen[y]);
    }
    printf("\nUse A/D to move left/right. Press Ctrl+C to exit.\n");
}

// Clear the terminal screen
void clear_screen() {
    printf("\033[H\033[J");
}

// Update alien positions
void update_aliens() {
    for(int i = 0; i < ALIEN_COUNT; i++) {
        if (aliens[i] < WIDTH) {
            aliens[i]++;
            if (aliens[i] >= WIDTH) {
                game_over = 1;
            }
        }
    }
}

// Handle user input
void handle_input() {
    if (kbhit()) {
        char ch = getchar();
        if (ch == 'a' && player_pos > 0) {
            player_pos--;
        } else if (ch == 'd' && player_pos < WIDTH - 1) {
            player_pos++;
        }
    }
}

// Handle SIGINT to gracefully exit
void signal_handler(int sig) {
    game_over = 1;
}

int main() {
    setup_terminal();
    signal(SIGINT, signal_handler);
    init_aliens();

    while (!game_over) {
        draw();
        handle_input();
        update_aliens();
        usleep(100000); // Sleep for 0.1 seconds
    }

    reset_terminal();
    printf("Game Over! You have been invaded!\n");
    return 0;
}