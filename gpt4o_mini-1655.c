//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define MAX_VEHICLES 5
#define NAME_LENGTH 30
#define DEFAULT_BATTERY 100

typedef struct {
    char name[NAME_LENGTH];
    int battery;
    float speed;
    float position;
    int controlMode; // 0 for manual, 1 for autonomous
} Vehicle;

void initializeVehicle(Vehicle *v, const char *name) {
    strncpy(v->name, name, NAME_LENGTH);
    v->battery = DEFAULT_BATTERY;
    v->speed = 0.0;
    v->position = 0.0;
    v->controlMode = 0; // default to manual
}

void displayVehicleStatus(Vehicle *v) {
    printf("Vehicle Name: %s\n", v->name);
    printf("Battery Level: %d%%\n", v->battery);
    printf("Speed: %.2f m/s\n", v->speed);
    printf("Position: %.2f m\n", v->position);
    printf("Control Mode: %s\n", v->controlMode ? "Autonomous" : "Manual");
    printf("-------------------------------------\n");
}

void updateVehicle(Vehicle *v) {
    if (v->battery > 0) {
        v->position += v->speed;
        v->battery--;
    }
}

void toggleControlMode(Vehicle *v) {
    v->controlMode = !v->controlMode;
    printf("Switched to %s mode.\n", v->controlMode ? "Autonomous" : "Manual");
}

void manualControl(Vehicle *v) {
    char input;
    printf("Manual Control - Use W (forward), S (backward), A (adjust speed), T (toggle mode), Q (quit): \n");
    
    while (1) {
        input = getchar();
        if (input == 'W' || input == 'w') {
            v->speed += 1.0;
            printf("Accelerating. Speed: %.2f m/s\n", v->speed);
        } else if (input == 'S' || input == 's') {
            v->speed -= 1.0;
            if (v->speed < 0) v->speed = 0;
            printf("Decelerating. Speed: %.2f m/s\n", v->speed);
        } else if (input == 'A' || input == 'a') {
            printf("Current Speed: %.2f m/s, Battery Level: %d%%\n", v->speed, v->battery);
        } else if (input == 'T' || input == 't') {
            toggleControlMode(v);
            break; // exit loop to switch modes
        } else if (input == 'Q' || input == 'q') {
            printf("Exiting manual control.\n");
            break;
        }
        updateVehicle(v);
        displayVehicleStatus(v);
    }
}

void autonomousControl(Vehicle *v) {
    printf("Autonomous Control - Vehicle moving...\n");
    v->speed = 2.0; // set a default speed for autonomous mode
    while (v->battery > 0) {
        updateVehicle(v);
        printf("Autonomous mode: Position: %.2f m, Speed: %.2f m/s, Battery: %d%%\n", 
                v->position, v->speed, v->battery);
        sleep(1); // simulate time passing
    }
    printf("Battery depleted in autonomous mode. Vehicle stopping.\n");
}

int main() {
    Vehicle vehicles[MAX_VEHICLES];
    char vehicleNames[MAX_VEHICLES][NAME_LENGTH] = {"RoverX", "DroneN", "HexaBot", "MechaTruck", "AutoCar"};
    for (int i = 0; i < MAX_VEHICLES; i++) {
        initializeVehicle(&vehicles[i], vehicleNames[i]);
    }
    
    int choice;
    printf("Welcome to the Futuristic Remote Control Vehicle Simulator!\n");
    printf("Select a vehicle to control (0-%d): ", MAX_VEHICLES - 1);
    scanf("%d", &choice);
    
    if (choice < 0 || choice >= MAX_VEHICLES) {
        printf("Invalid choice. Exiting...\n");
        return 1;
    }
    
    Vehicle *selectedVehicle = &vehicles[choice];
    
    while (1) {
        char mode;
        displayVehicleStatus(selectedVehicle);
        
        printf("Choose Control Mode (M for manual, A for autonomous, Q to quit): ");
        getchar(); // to consume the remaining newline
        mode = getchar();
        
        if (mode == 'M' || mode == 'm') {
            manualControl(selectedVehicle);
        } else if (mode == 'A' || mode == 'a') {
            autonomousControl(selectedVehicle);
            break; // exit after autonomous mode
        } else if (mode == 'Q' || mode == 'q') {
            printf("Exiting simulation.\n");
            break;
        }
    }
    return 0;
}