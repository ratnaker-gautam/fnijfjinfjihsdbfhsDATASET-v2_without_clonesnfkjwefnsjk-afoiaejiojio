//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define GHOST_COUNT 2

char grid[HEIGHT][WIDTH];
int pacmanX, pacmanY;
int ghosts[GHOST_COUNT][2]; // Format: {ghostX, ghostY}
int score = 0;

// Function to set terminal to raw mode
void set_raw_mode() {
    struct termios new_settings;
    tcgetattr(0, &new_settings);
    new_settings.c_lflag &= ~ICANON;
    new_settings.c_lflag &= ~ECHO;
    tcsetattr(0, TCSANOW, &new_settings);
}

// Function to reset terminal to normal mode
void reset_terminal() {
    struct termios new_settings;
    tcgetattr(0, &new_settings);
    new_settings.c_lflag |= ICANON;
    new_settings.c_lflag |= ECHO;
    tcsetattr(0, TCSANOW, &new_settings);
}

// Function to check if a character is ready for reading
int kbhit() {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);

    int ch = getchar();

    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);
    
    if(ch != EOF) { 
        ungetc(ch, stdin);
        return 1; 
    }
    return 0;
}

// Function to initialize the grid
void initialize_grid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == 0 || y == HEIGHT - 1 || x == 0 || x == WIDTH - 1) {
                grid[y][x] = '#'; // Wall
            } else {
                grid[y][x] = ' '; // Empty space
            }
        }
    }

    // Set initial positions
    pacmanX = 1;
    pacmanY = 1;
    grid[pacmanY][pacmanX] = 'P';

    // Place ghosts
    for (int i = 0; i < GHOST_COUNT; i++) {
        ghosts[i][0] = rand() % (WIDTH - 2) + 1;
        ghosts[i][1] = rand() % (HEIGHT - 2) + 1;
        grid[ghosts[i][1]][ghosts[i][0]] = 'G';
    }

    // Fill some dots
    for (int y = 1; y < HEIGHT - 1; y++) {
        for (int x = 1; x < WIDTH - 1; x++) {
            if (grid[y][x] == ' ') {
                grid[y][x] = '.';
            }
        }
    }
}

// Function to display the grid
void display_grid() {
    system("clear"); // Clear the terminal
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(grid[y][x]);
        }
        putchar('\n');
    }
    printf("Score: %d\n", score);
}

// Function to move Pac-Man
void move_pacman(int dx, int dy) {
    int newX = pacmanX + dx;
    int newY = pacmanY + dy;

    if (grid[newY][newX] != '#') {
        if (grid[newY][newX] == '.') {
            score++;
        }

        // Update grid
        grid[pacmanY][pacmanX] = ' '; // Clear old position
        pacmanX = newX;
        pacmanY = newY;
        grid[pacmanY][pacmanX] = 'P'; // Set new position
    }
}

// Function to update ghosts' positions
void move_ghosts() {
    for (int i = 0; i < GHOST_COUNT; i++) {
        int dx = rand() % 3 - 1; // Random move: -1, 0, or 1
        int dy = rand() % 3 - 1;

        int newX = ghosts[i][0] + dx;
        int newY = ghosts[i][1] + dy;

        if (grid[newY][newX] != '#') {
            grid[ghosts[i][1]][ghosts[i][0]] = ' '; // Clear ghost's old position
            ghosts[i][0] = newX;
            ghosts[i][1] = newY;
            grid[ghosts[i][1]][ghosts[i][0]] = 'G'; // Update ghost's new position
        }
    }
}

// Main function
int main() {
    set_raw_mode();
    initialize_grid();

    while (1) {
        display_grid();
        if (kbhit()) {
            char c = getchar();
            if (c == 'q') break; // Quit game
            else if (c == 'w') move_pacman(0, -1); // Up
            else if (c == 's') move_pacman(0, 1);  // Down
            else if (c == 'a') move_pacman(-1, 0); // Left
            else if (c == 'd') move_pacman(1, 0);  // Right
        }

        move_ghosts(); // Move ghosts after player
        usleep(100000); // Sleep for a short period to control speed
    }

    reset_terminal();
    printf("Game Over! Final Score: %d\n", score);
    return 0;
}