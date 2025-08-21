//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define GHOSTS 4

char grid[HEIGHT][WIDTH];
int pacman_x, pacman_y;
int ghost_x[GHOSTS], ghost_y[GHOSTS];
int score = 0;

// Function to initialize the game grid
void initialize_game() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = ' ';
        }
    }
    // Place pacman at the center
    pacman_x = WIDTH / 2;
    pacman_y = HEIGHT / 2;

    // Place dots in the grid
    for (int i = 1; i < HEIGHT-1; i++) {
        for (int j = 1; j < WIDTH-1; j++) {
            if (grid[i][j] == ' ') {
                grid[i][j] = '.';
            }
        }
    }
    // Initialize ghost positions randomly
    for (int i = 0; i < GHOSTS; i++) {
        ghost_x[i] = rand() % (WIDTH - 2) + 1;
        ghost_y[i] = rand() % (HEIGHT - 2) + 1;
    }
}

// Function to display the game status
void display() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == pacman_y && j == pacman_x) {
                printf("C");  // C represents Pac-Man
            } else {
                int ghost_found = 0;
                for (int k = 0; k < GHOSTS; k++) {
                    if (i == ghost_y[k] && j == ghost_x[k]) {
                        printf("G");  // G represents Ghost
                        ghost_found = 1;
                        break;
                    }
                }
                if (!ghost_found) {
                    printf("%c", grid[i][j]);
                }
            }
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

// Function to get the user input without pressing enter
int kbhit() {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    
    return 0;
}

// Function to get the key pressed
char get_input() {
    if (kbhit()) {
        return getchar();
    }
    return 0;
}

// Function to move pacman
void move(int dx, int dy) {
    int new_x = pacman_x + dx;
    int new_y = pacman_y + dy;
    
    if (new_x > 0 && new_x < WIDTH - 1 && new_y > 0 && new_y < HEIGHT - 1) {
        if (grid[new_y][new_x] == '.') {
            score++;
            grid[new_y][new_x] = ' ';
        }
        pacman_x = new_x;
        pacman_y = new_y;
    }
}

// Function to move ghosts randomly
void move_ghosts() {
    for (int i = 0; i < GHOSTS; i++) {
        int move_direction = rand() % 4;
        int dx = 0, dy = 0;

        switch (move_direction) {
            case 0: dx = 1; break; // Move right
            case 1: dx = -1; break; // Move left
            case 2: dy = 1; break; // Move down
            case 3: dy = -1; break; // Move up
        }

        int new_x = ghost_x[i] + dx;
        int new_y = ghost_y[i] + dy;

        // Check boundaries
        if (new_x > 0 && new_x < WIDTH - 1 && new_y > 0 && new_y < HEIGHT - 1) {
            ghost_x[i] = new_x;
            ghost_y[i] = new_y;
        }
    }
}

// Main game loop
int main() {
    srand(time(NULL));
    initialize_game();

    while (1) {
        display();
        char input = get_input();

        switch (input) {
            case 'w': move(0, -1); break; // Up
            case 's': move(0, 1); break; // Down
            case 'a': move(-1, 0); break; // Left
            case 'd': move(1, 0); break; // Right
            case 'q': 
                printf("Exiting game. Your score: %d\n", score);
                return 0;
        }

        move_ghosts();

        // Check for ghost collision
        for (int i = 0; i < GHOSTS; i++) {
            if (ghost_x[i] == pacman_x && ghost_y[i] == pacman_y) {
                printf("Caught by a ghost! Game Over! Your score: %d\n", score);
                return 0;
            }
        }

        usleep(200000); // Delay for movement visualization
    }

    return 0;
}