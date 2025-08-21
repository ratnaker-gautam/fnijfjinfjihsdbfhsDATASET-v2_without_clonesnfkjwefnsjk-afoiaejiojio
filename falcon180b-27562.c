//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
void display_menu();
void get_input(char *input);
int is_valid_input(char *input);
void fly_drone(char *direction);
void land_drone();
void take_picture();

// Global variables
int drone_status = 0;

int main() {
    char input[100];
    int choice;

    display_menu();

    // Main loop
    while(1) {
        get_input(input);

        if(is_valid_input(input)) {
            choice = atoi(input);

            switch(choice) {
                case 1:
                    fly_drone("forward");
                    break;
                case 2:
                    fly_drone("backward");
                    break;
                case 3:
                    fly_drone("left");
                    break;
                case 4:
                    fly_drone("right");
                    break;
                case 5:
                    land_drone();
                    break;
                case 6:
                    take_picture();
                    break;
                default:
                    printf("Invalid choice\n");
                    break;
            }
        } else {
            printf("Invalid input\n");
        }
    }

    return 0;
}

// Function to display menu
void display_menu() {
    printf("Drone Remote Control Menu:\n");
    printf("1. Fly forward\n");
    printf("2. Fly backward\n");
    printf("3. Fly left\n");
    printf("4. Fly right\n");
    printf("5. Land drone\n");
    printf("6. Take picture\n");
}

// Function to get input from user
void get_input(char *input) {
    printf("Enter your choice: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0';
}

// Function to validate user input
int is_valid_input(char *input) {
    int i;
    for(i=0; i<strlen(input); i++) {
        if(!isdigit(input[i])) {
            return 0;
        }
    }
    return 1;
}

// Function to fly drone in specified direction
void fly_drone(char *direction) {
    printf("Drone is flying %s\n", direction);
}

// Function to land drone
void land_drone() {
    printf("Drone is landing\n");
}

// Function to take picture
void take_picture() {
    printf("Picture taken\n");
}