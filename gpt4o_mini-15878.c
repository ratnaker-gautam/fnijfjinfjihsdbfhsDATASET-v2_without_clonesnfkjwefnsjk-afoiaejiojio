//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the vehicle structure
typedef struct {
    char name[50];
    float speed;
    char direction[10];
    int is_honking;
} Vehicle;

// Function prototypes
void initialize_vehicle(Vehicle* v, const char* name);
void display_vehicle_status(const Vehicle* v);
void change_speed(Vehicle* v, float speed);
void change_direction(Vehicle* v, const char* direction);
void honk_horn(Vehicle* v);
void display_menu();
void handle_user_input(Vehicle* v);

int main() {
    Vehicle rc_vehicle;
    initialize_vehicle(&rc_vehicle, "RC Car");

    handle_user_input(&rc_vehicle);
    
    return 0;
}

// Initialize vehicle details
void initialize_vehicle(Vehicle* v, const char* name) {
    strncpy(v->name, name, sizeof(v->name) - 1);
    v->speed = 0.0;
    strncpy(v->direction, "Stationary", sizeof(v->direction) - 1);
    v->is_honking = 0;
}

// Display the vehicle's status
void display_vehicle_status(const Vehicle* v) {
    printf("Vehicle: %s\n", v->name);
    printf("Speed: %.2f km/h\n", v->speed);
    printf("Direction: %s\n", v->direction);
    printf("Horn Status: %s\n", v->is_honking ? "Honking" : "Not Honking");
}

// Change the speed of the vehicle
void change_speed(Vehicle* v, float speed) {
    v->speed = speed;
    printf("Speed set to %.2f km/h\n", v->speed);
}

// Change the direction of the vehicle
void change_direction(Vehicle* v, const char* direction) {
    strncpy(v->direction, direction, sizeof(v->direction) - 1);
    printf("Direction set to %s\n", v->direction);
}

// Honk the vehicle's horn
void honk_horn(Vehicle* v) {
    v->is_honking = !v->is_honking;
    printf("%s the horn!\n", v->is_honking ? "Honking" : "Stopped honking");
}

// Display menu to user
void display_menu() {
    printf("\n--- RC Vehicle Control Menu ---\n");
    printf("1. View Vehicle Status\n");
    printf("2. Change Speed\n");
    printf("3. Change Direction\n");
    printf("4. Honk Horn\n");
    printf("5. Exit\n");
    printf("-------------------------------\n");
}

// Handle user input for vehicle control
void handle_user_input(Vehicle* v) {
    int choice;
    float speed;
    char direction[10];

    while (1) {
        display_menu();
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                display_vehicle_status(v);
                break;
            case 2:
                printf("Enter speed (km/h): ");
                scanf("%f", &speed);
                change_speed(v, speed);
                break;
            case 3:
                printf("Enter direction (Forward, Backward, Left, Right): ");
                scanf("%s", direction);
                change_direction(v, direction);
                break;
            case 4:
                honk_horn(v);
                break;
            case 5:
                printf("Exiting program...\n");
                exit(0);
                break;
            default:
                printf("Invalid choice, please try again.\n");
        }
    }
}