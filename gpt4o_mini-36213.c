//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define DRONE_FLIGHT_TIME 30 // seconds
#define MAX_SPEED 100
#define MIN_SPEED 0
#define ACCELERATION 10

// Structure to hold the drone's state
typedef struct {
    int speed;
    char direction;
    char mode; // 'M' for Manual, 'A' for Automatic
} Drone;

// Function prototypes
void configureTerminal();
void resetTerminal();
void clearScreen();
void printDroneStatus(Drone drone);
void manualControl(Drone *drone);
void automaticControl(Drone *drone);
int getch();

int main() {
    // Creates a drone instance
    Drone drone = {0, 'N', 'M'};
    configureTerminal();

    while (1) {
        clearScreen();
        printDroneStatus(drone);
        printf("Select Mode:\n");
        printf("[M] Manual Control\n");
        printf("[A] Automatic Control\n");
        printf("[Q] Quit\n");
        char choice = getch();
        if (choice == 'Q') {
            printf("Shutting down the drone control system...\n");
            break;
        } else if (choice == 'M') {
            drone.mode = 'M';
            manualControl(&drone);
        } else if (choice == 'A') {
            drone.mode = 'A';
            automaticControl(&drone);
        }
    }
    
    resetTerminal();
    return 0;
}

// Configures the terminal for input control
void configureTerminal() {
    struct termios newt;

    tcgetattr(STDIN_FILENO, &newt); // Get current terminal settings
    newt.c_lflag &= ~(ICANON | ECHO); // Disable canonical mode & echo
    tcsetattr(STDIN_FILENO, TCSANOW, &newt); // Set new terminal attributes
}

// Resets the terminal settings to default
void resetTerminal() {
    struct termios newt;
    tcgetattr(STDIN_FILENO, &newt); // Get current terminal settings
    newt.c_lflag |= (ICANON | ECHO); // Enable canonical mode & echo
    tcsetattr(STDIN_FILENO, TCSANOW, &newt); // Apply new terminal attributes
}

// Clears the terminal screen
void clearScreen() {
    printf("\033[H\033[J");
}

// Prints the current drone status
void printDroneStatus(Drone drone) {
    printf("Drone Status:\n");
    printf("Speed: %d\n", drone.speed);
    printf("Direction: %c\n", drone.direction);
    printf("Mode: %c\n", drone.mode);
}

// Manual control function for the drone
void manualControl(Drone *drone) {
    while (drone->mode == 'M') {
        printf("Adjust Speed (- to decrease, + to increase):\n");
        char action = getch();
        if (action == '-' && drone->speed > MIN_SPEED) {
            drone->speed -= ACCELERATION;
        } else if (action == '+' && drone->speed < MAX_SPEED) {
            drone->speed += ACCELERATION;
        } else if (action == 'Q') {
            drone->mode = 'M'; // Exit manual mode
            break;
        }
        printf("Current Speed: %d\n", drone->speed);
        sleep(1);
    }
}

// Automatic control function simulating pre-defined behavior
void automaticControl(Drone *drone) {
    int timer = 0;
    while (drone->mode == 'A' && timer < DRONE_FLIGHT_TIME) {
        drone->speed = (timer % 2 == 0) ? ACCELERATION : MAX_SPEED; // Alternates speed
        drone->direction = (timer % 3 == 0) ? 'N' : 'S'; // Alternates direction
        
        printf("Automatic Mode - Speed: %d, Direction: %c\n", drone->speed, drone->direction);
        sleep(1);
        timer++;
    }
    
    // After flight time, switch back to manual mode
    drone->mode = 'M';
}

// Reads a single character from standard input
int getch() {
    int ch = getchar();
    return ch;
}