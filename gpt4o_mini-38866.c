//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <termios.h>
#include <fcntl.h>

#define GRID_SIZE 10
#define EMPTY ' '
#define OBSTACLE '#'
#define ROBOT 'R'

char grid[GRID_SIZE][GRID_SIZE];
int robot_x = 1;
int robot_y = 1;
int running = 1;

// Function to set the terminal to raw mode to read single characters
void set_raw_mode() {
    struct termios term;
    tcgetattr(STDIN_FILENO, &term);
    term.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &term);
}

// Function to reset the terminal to original mode
void reset_terminal_mode() {
    struct termios term;
    tcgetattr(STDIN_FILENO, &term);
    term.c_lflag |= (ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &term);
}

// Function to draw the grid
void draw_grid() {
    system("clear");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            putchar(grid[i][j]);
        }
        putchar('\n');
    }
}

// Function to move the robot
void move_robot(int dx, int dy) {
    if (robot_x + dx >= 0 && robot_x + dx < GRID_SIZE &&
        robot_y + dy >= 0 && robot_y + dy < GRID_SIZE &&
        grid[robot_x + dx][robot_y + dy] != OBSTACLE) {
        
        grid[robot_x][robot_y] = EMPTY; // Clear previous position
        robot_x += dx;
        robot_y += dy;
        grid[robot_x][robot_y] = ROBOT; // Set new position
    }
}

// Function to generate random obstacles
void generate_obstacles(int count) {
    for (int i = 0; i < count; i++) {
        int x = rand() % GRID_SIZE;
        int y = rand() % GRID_SIZE;
        if (grid[x][y] == EMPTY) {
            grid[x][y] = OBSTACLE;
        }
    }
}

// Function to run the main control loop
void* control_loop(void* args) {
    set_raw_mode();
    while (running) {
        char command = getchar();
        switch (command) {
            case 'w': move_robot(-1, 0); break; // Up
            case 's': move_robot(1, 0); break;  // Down
            case 'a': move_robot(0, -1); break; // Left
            case 'd': move_robot(0, 1); break;  // Right
            case 'q': running = 0; break;        // Quit
        }
        draw_grid();
    }
    reset_terminal_mode();
    return NULL;
}

int main() {
    // Initialize the grid and robot's position
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = EMPTY;
        }
    }
    grid[robot_x][robot_y] = ROBOT;

    // Seed the random number generator
    srand(time(NULL));
    generate_obstacles(10); // Generate 10 random obstacles

    // Start the control loop in a separate thread
    pthread_t control_thread;
    pthread_create(&control_thread, NULL, control_loop, NULL);

    // Keep main thread active until the control loop completes
    pthread_join(control_thread, NULL);
    
    printf("Robot has exited. Bye!\n");
    return 0;
}