//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>
#include <signal.h>

#define MAX_VEHICLES 10
#define COMMAND_BUFFER_SIZE 100

typedef struct {
    char id[10];
    int speed;
    int direction;
} Vehicle;

Vehicle fleet[MAX_VEHICLES];
int fleet_size = 0;
int running = 1;

// Function to configure terminal for single character input
void configure_terminal() {
    struct termios attributes;
    tcgetattr(STDIN_FILENO, &attributes);
    attributes.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &attributes);
}

// Function to reset terminal configuration
void reset_terminal() {
    struct termios attributes;
    tcgetattr(STDIN_FILENO, &attributes);
    attributes.c_lflag |= (ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &attributes);
}

// Signal handling function to gracefully terminate the program
void signal_handler(int signal) {
    running = 0;
}

// Function to create a vehicle
void create_vehicle(const char* id, int speed, int direction) {
    if (fleet_size < MAX_VEHICLES) {
        strncpy(fleet[fleet_size].id, id, 10);
        fleet[fleet_size].speed = speed;
        fleet[fleet_size].direction = direction;
        fleet_size++;
    } else {
        printf("Fleet capacity reached! Cannot create more vehicles.\n");
    }
}

// Function to update vehicle state
void update_vehicle(Vehicle* vehicle) {
    printf("Vehicle ID: %s, Speed: %d, Direction: %d\n", vehicle->id, vehicle->speed, vehicle->direction);
}

// Function to display fleet status
void display_fleet() {
    printf("Current Fleet Status:\n");
    for (int i = 0; i < fleet_size; i++) {
        update_vehicle(&fleet[i]);
    }
    printf("\n");
}

// Function to control vehicle based on received command
void control_vehicle(char command) {
    for (int i = 0; i < fleet_size; i++) {
        if (command == 'u') fleet[i].speed += 10; // Increase speed
        else if (command == 'd') fleet[i].speed -= 10; // Decrease speed
        else if (command == 'l') fleet[i].direction = (fleet[i].direction + 90) % 360; // Turn left
        else if (command == 'r') fleet[i].direction = (fleet[i].direction - 90 + 360) % 360; // Turn right
        else if (command == 's') fleet[i].speed = 0; // Stop vehicle
    }
    
    display_fleet();
}

// Main function
int main() {
    signal(SIGINT, signal_handler);
    
    // Setting up terminal
    configure_terminal();
    
    // Create sample vehicles
    create_vehicle("RC01", 20, 0);
    create_vehicle("RC02", 15, 45);
    
    printf("Remote Control Vehicle Simulation\n");
    printf("Control Commands:\n");
    printf("u - Increase Speed\n");
    printf("d - Decrease Speed\n");
    printf("l - Turn Left\n");
    printf("r - Turn Right\n");
    printf("s - Stop Vehicle\n");
    printf("q - Quit\n\n");
    
    char command;
    while (running) {
        printf("Enter command: ");
        read(STDIN_FILENO, &command, 1);
        printf("\n");
        
        if (command == 'q') {
            break; // Exit condition
        }
        
        control_vehicle(command);
        usleep(500000); // Sleep for half a second for better user experience
    }
    
    reset_terminal();
    printf("Simulation ended. Goodbye!\n");
    
    return 0;
}