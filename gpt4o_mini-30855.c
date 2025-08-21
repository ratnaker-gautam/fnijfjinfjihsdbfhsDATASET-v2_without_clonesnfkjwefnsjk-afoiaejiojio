//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define GRID_WIDTH 20
#define GRID_HEIGHT 10

typedef struct {
    int x, y;
} Vehicle;

// Function to set terminal settings
void set_terminal_raw() {
    struct termios newt;

    tcgetattr(STDIN_FILENO, &newt);
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &newt);
}

// Function to reset terminal settings
void reset_terminal() {
    struct termios newt;

    tcgetattr(STDIN_FILENO, &newt);
    newt.c_lflag |= (ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &newt);
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int temp;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    temp = read(STDIN_FILENO, &ch, 1);
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if(temp < 0) return 0;
    else return 1;
}

// Function to print the grid
void print_grid(Vehicle vehicle) {
    system("clear");
    printf("Welcome to the Cyberpunk Remote Vehicle Simulation!\n");
    printf("Controls: Arrow Keys to move (↑ ↓ ← →), 'q' to exit\n\n");

    for(int i = 0; i < GRID_HEIGHT; i++) {
        for(int j = 0; j < GRID_WIDTH; j++) {
            if(i == vehicle.y && j == vehicle.x) {
                printf("🚗 ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

// Main function to run the simulation
int main() {
    Vehicle vehicle = {GRID_WIDTH / 2, GRID_HEIGHT / 2};
    char input;

    set_terminal_raw();

    while(1) {
        print_grid(vehicle);

        // Check for user input
        if(kbhit()) {
            input = getchar();

            // Control vehicle with arrow keys or 'q' to quit
            switch(input) {
                case 27: // Escape character
                    getchar(); // Skip the [
                    switch(getchar()) {
                        case 'A': // Up
                            if(vehicle.y > 0) vehicle.y--;
                            break;
                        case 'B': // Down
                            if(vehicle.y < GRID_HEIGHT - 1) vehicle.y++;
                            break;
                        case 'C': // Right
                            if(vehicle.x < GRID_WIDTH - 1) vehicle.x++;
                            break;
                        case 'D': // Left
                            if(vehicle.x > 0) vehicle.x--;
                            break;
                    }
                    break;
                case 'q': // Exit
                    reset_terminal();
                    exit(0);
                    break;
            }
        }
        usleep(100000); // Sleep for 100 milliseconds
    }

    reset_terminal();
    return 0;
}