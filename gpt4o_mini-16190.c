//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_SPEED 100
#define MIN_SPEED 0
#define MAX_BATTERY 100
#define MIN_BATTERY 0

typedef struct {
    char name[50];
    int speed;
    int battery_level;
    int is_on;
} RC_Vehicle;

void init_vehicle(RC_Vehicle* vehicle, const char* name) {
    strncpy(vehicle->name, name, sizeof(vehicle->name) - 1);
    vehicle->name[sizeof(vehicle->name) - 1] = '\0';  // Ensure null termination
    vehicle->speed = 0;
    vehicle->battery_level = MAX_BATTERY;
    vehicle->is_on = 0;
}

void power_on(RC_Vehicle* vehicle) {
    if (vehicle->battery_level <= 0) {
        printf("%s cannot power on. Battery is empty!\n", vehicle->name);
        return;
    }
    vehicle->is_on = 1;
    printf("%s powered on\n", vehicle->name);
}

void power_off(RC_Vehicle* vehicle) {
    vehicle->is_on = 0;
    vehicle->speed = 0;
    printf("%s powered off\n", vehicle->name);
}

void accelerate(RC_Vehicle* vehicle, int increase) {
    if (!vehicle->is_on) {
        printf("%s is off. Cannot accelerate!\n", vehicle->name);
        return;
    }
    vehicle->speed += increase;
    if (vehicle->speed > MAX_SPEED) {
        vehicle->speed = MAX_SPEED;
    }
    vehicle->battery_level -= (increase / 10);
    if (vehicle->battery_level < MIN_BATTERY) {
        vehicle->battery_level = MIN_BATTERY;
    }
    printf("%s accelerates to %d\n", vehicle->name, vehicle->speed);
}

void decelerate(RC_Vehicle* vehicle, int decrease) {
    if (!vehicle->is_on) {
        printf("%s is off. Cannot decelerate!\n", vehicle->name);
        return;
    }
    vehicle->speed -= decrease;
    if (vehicle->speed < MIN_SPEED) {
        vehicle->speed = MIN_SPEED;
    }
    printf("%s decelerates to %d\n", vehicle->name, vehicle->speed);
}

void check_battery(RC_Vehicle* vehicle) {
    printf("Battery level of %s: %d%%\n", vehicle->name, vehicle->battery_level);
    if (vehicle->battery_level <= 0) {
        printf("Warning: %s battery empty! Please recharge.\n", vehicle->name);
    }
}

void recharge_battery(RC_Vehicle* vehicle) {
    vehicle->battery_level = MAX_BATTERY;
    printf("%s is recharged to %d%% battery level\n", vehicle->name, vehicle->battery_level);
}

void display_status(const RC_Vehicle* vehicle) {
    printf("Vehicle: %s\n", vehicle->name);
    printf("Status: %s\n", vehicle->is_on ? "ON" : "OFF");
    printf("Current Speed: %d\n", vehicle->speed);
    printf("Battery Level: %d%%\n", vehicle->battery_level);
    printf("-------------------------\n");
}

int main() {
    RC_Vehicle myCar;
    init_vehicle(&myCar, "Rally Racer");

    char command[50];
    
    while (1) {
        printf("Enter command (power_on, power_off, accelerate <value>, decelerate <value>, check_battery, recharge, status, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0;  // Remove newline

        if (strcmp(command, "power_on") == 0) {
            power_on(&myCar);
        } else if (strcmp(command, "power_off") == 0) {
            power_off(&myCar);
        } else if (strncmp(command, "accelerate ", 11) == 0) {
            int increase = atoi(command + 11);
            accelerate(&myCar, increase);
        } else if (strncmp(command, "decelerate ", 11) == 0) {
            int decrease = atoi(command + 11);
            decelerate(&myCar, decrease);
        } else if (strcmp(command, "check_battery") == 0) {
            check_battery(&myCar);
        } else if (strcmp(command, "recharge") == 0) {
            recharge_battery(&myCar);
        } else if (strcmp(command, "status") == 0) {
            display_status(&myCar);
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }

    return 0;
}