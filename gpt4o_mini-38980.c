//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10

char map[HEIGHT][WIDTH + 1];
int pac_pos_x, pac_pos_y;
int score = 0;

// Function to set terminal to raw mode
void set_raw_mode() {
    struct termios new_termios;

    tcgetattr(STDIN_FILENO, &new_termios);
    new_termios.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_termios);
}

// Function to reset terminal to normal mode
void reset_terminal_mode() {
    struct termios new_termios;

    tcgetattr(STDIN_FILENO, &new_termios);
    new_termios.c_lflag |= (ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_termios);
}

// Function to check if input is available
int kbhit() {
    struct termios oldt, newt;
    int oldf;
    char ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~ICANON;
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    
    if (read(STDIN_FILENO, &ch, 1) == 1) {
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        fcntl(STDIN_FILENO, F_SETFL, oldf);
        return ch;
    }
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    return 0;
}

// Function to initialize the game
void init_game() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                map[i][j] = '#'; // Borders
            } else {
                map[i][j] = (rand() % 100 < 30) ? '.' : ' '; // 30% chance of food
            }
        }
    }
    pac_pos_x = HEIGHT / 2;
    pac_pos_y = WIDTH / 2;
    map[pac_pos_x][pac_pos_y] = 'P'; // Start position of Pac-Man
}

// Function to draw the game state
void draw_game() {
    system("clear"); // Clear the terminal for rendering
    for (int i = 0; i < HEIGHT; i++) {
        printf("%s\n", map[i]);
    }
    printf("Score: %d\n", score);
}

// Function to update the Pac-Man's position and score
void update_position(int new_x, int new_y) {
    if (map[new_x][new_y] == '.') {
        score++;
    }
    map[pac_pos_x][pac_pos_y] = ' '; // Clear old position
    pac_pos_x = new_x;
    pac_pos_y = new_y;
    map[pac_pos_x][pac_pos_y] = 'P'; // New position
}

// Main game loop
int main() {
    set_raw_mode();
    init_game();

    while (1) {
        draw_game();
        int key = kbhit();

        if (key) {
            if (key == 'q') {
                break; // Quit game
            } else if (key == 'w' && pac_pos_x > 1) {
                update_position(pac_pos_x - 1, pac_pos_y); // Move up
            } else if (key == 's' && pac_pos_x < HEIGHT - 2) {
                update_position(pac_pos_x + 1, pac_pos_y); // Move down
            } else if (key == 'a' && pac_pos_y > 1) {
                update_position(pac_pos_x, pac_pos_y - 1); // Move left
            } else if (key == 'd' && pac_pos_y < WIDTH - 2) {
                update_position(pac_pos_x, pac_pos_y + 1); // Move right
            }
        }
        usleep(100000); // Sleep for a short period to make the input smoother
    }

    reset_terminal_mode();
    return 0;
}