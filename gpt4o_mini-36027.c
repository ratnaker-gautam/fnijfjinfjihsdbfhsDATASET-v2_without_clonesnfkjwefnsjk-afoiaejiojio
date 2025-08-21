//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <signal.h>
#include <pthread.h>

#define VEHICLE_LENGTH 12 // Length of the vehicle character representation
#define ROAD_LENGTH 50 // Length of the road

typedef struct {
    int position;
    char direction; // 'N', 'S', 'E', 'W'
    char name[VEHICLE_LENGTH];
} Vehicle;

Vehicle vehicle;

// Function to set terminal to raw mode (non-blocking input)
void setRawMode() {
    struct termios raw;
    tcgetattr(STDIN_FILENO, &raw);
    raw.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

// Function to reset terminal to normal mode
void resetMode() {
    struct termios orig;
    tcgetattr(STDIN_FILENO, &orig);
    orig.c_lflag |= (ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig);
}

// Function to display the vehicle position on the road
void displayVehicle() {
    printf("\033[H\033[J"); // Clear screen
    for (int i = 0; i < ROAD_LENGTH; i++) {
        if (i == vehicle.position) {
            printf("%s", vehicle.name);
            i += strlen(vehicle.name) - 1; // Skip the vehicle length
        } else {
            printf("-");
        }
    }
    printf("\nDirection: %c\n", vehicle.direction);
    fflush(stdout);
}

// Function to update vehicle position based on the direction
void updateVehiclePosition() {
    switch (vehicle.direction) {
        case 'N': vehicle.position = (vehicle.position - 1 < 0) ? 0 : vehicle.position - 1; break;
        case 'S': vehicle.position = (vehicle.position + 1 >= ROAD_LENGTH) ? ROAD_LENGTH - 1 : vehicle.position + 1; break;
        case 'E': vehicle.position = (vehicle.position + 5 >= ROAD_LENGTH) ? ROAD_LENGTH - 1 : vehicle.position + 5; break;
        case 'W': vehicle.position = (vehicle.position - 5 < 0) ? 0 : vehicle.position - 5; break;
    }
}

// Asynchronous input handling
void* inputHandler(void* arg) {
    char ch;
    while (1) {
        if (read(STDIN_FILENO, &ch, 1) > 0) {
            switch (ch) {
                case 'w': vehicle.direction = 'N'; break;
                case 's': vehicle.direction = 'S'; break;
                case 'd': vehicle.direction = 'E'; break;
                case 'a': vehicle.direction = 'W'; break;
                case 'q': exit(0); break; // Exit on 'q'
            }
            updateVehiclePosition();
            displayVehicle();
        }
    }
    return NULL;
}

// Main function
int main() {
    strcpy(vehicle.name, "[RC-Vehicle]");
    vehicle.position = ROAD_LENGTH / 2; // Start in the middle of the road
    vehicle.direction = 'N'; // Initial direction

    // Set terminal to raw mode
    setRawMode();

    pthread_t inputThread;
    if (pthread_create(&inputThread, NULL, inputHandler, NULL) != 0) {
        perror("Failed to create thread");
        return 1;
    }

    // Main loop to keep the program running
    while (1) {
        usleep(100000); // Sleep for 100ms to reduce CPU usage
    }

    // Reset terminal mode before exit
    resetMode();
    return 0;
}