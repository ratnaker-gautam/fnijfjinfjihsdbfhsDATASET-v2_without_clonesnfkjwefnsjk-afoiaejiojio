//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define ALIEN_ROWS 3
#define ALIEN_COLS 8

char grid[HEIGHT][WIDTH];
int player_x, score = 0;
int alien_x[ALIEN_ROWS][ALIEN_COLS], alien_y[ALIEN_ROWS][ALIEN_COLS];
int alien_count = 0;

struct termios orig_term_attr;

// Function to set terminal to raw mode
void set_raw_mode() {
    struct termios new_term_attr;
    tcgetattr(0, &orig_term_attr);
    new_term_attr = orig_term_attr;
    new_term_attr.c_lflag &= ~(ICANON | ECHO);
    new_term_attr.c_cc[VMIN] = 1;
    new_term_attr.c_cc[VTIME] = 0;
    tcsetattr(0, TCSANOW, &new_term_attr);
}

// Function to reset terminal settings
void reset_terminal() {
    tcsetattr(0, TCSANOW, &orig_term_attr);
}

// Function to check if a key has been pressed
int kbhit() {
    struct termios oldt, newt;
    int ch;
    int oldfcntl;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldfcntl = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldfcntl | O_NONBLOCK);

    ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldfcntl);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

// Function to initialize game grid
void init_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = ' ';
        }
    }
    player_x = WIDTH / 2;
    for (int i = 0; i < ALIEN_ROWS; i++) {
        for (int j = 0; j < ALIEN_COLS; j++) {
            alien_x[i][j] = j * 4 + 2; // Space between aliens
            alien_y[i][j] = i + 1;      // Position aliens in the first rows
            alien_count++;
        }
    }
}

// Function to draw the game grid
void draw_grid() {
    system("clear");  // Clear the console
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == HEIGHT - 1 && j == player_x) {
                putchar('^');  // Player character
            } else {
                char alien_char = ' ';
                for (int a = 0; a < ALIEN_ROWS; a++) {
                    for (int b = 0; b < ALIEN_COLS; b++) {
                        if (alien_x[a][b] == j && alien_y[a][b] == i) {
                            alien_char = 'A';  // Alien character
                            break;
                        }
                    }
                }
                putchar(alien_char);
            }
        }
        putchar('\n');
    }
    printf("Score: %d\n", score);
}

// Function to move the player
void move_player(int direction) {
    if (direction == -1 && player_x > 0) player_x--;
    if (direction == 1 && player_x < WIDTH - 1) player_x++;
}

// Main game loop
void game_loop() {
    while (1) {
        draw_grid();
        if (kbhit()) {
            char c = getchar();
            if (c == 'a') move_player(-1); // Move left
            if (c == 'd') move_player(1);  // Move right
            if (c == 'q') break;  // Quit game
        }
        usleep(200000); // Sleep for a while
    }
}

// Main function
int main() {
    set_raw_mode();
    init_grid();
    game_loop();
    reset_terminal();
    return 0;
}