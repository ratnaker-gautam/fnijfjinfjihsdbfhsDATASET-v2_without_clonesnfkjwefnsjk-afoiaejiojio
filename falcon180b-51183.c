//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159

int main() {

    // Initialize variables
    int choice;
    float speed, altitude, latitude, longitude, heading;

    // Drone control functions
    void fly(float speed, float heading) {
        printf("Drone is flying at %0.2f m/s in %0.2f degrees direction.\n", speed, heading);
    }

    void hover() {
        printf("Drone is hovering.\n");
    }

    void land() {
        printf("Drone is landing.\n");
    }

    // Navigation functions
    void navigate(float speed, float heading, float latitude, float longitude) {
        printf("Drone is navigating to (%0.2f, %0.2f) at %0.2f m/s in %0.2f degrees direction.\n", latitude, longitude, speed, heading);
    }

    void search(float speed, float altitude) {
        printf("Drone is searching at %0.2f m/s and %0.2f m altitude.\n", speed, altitude);
    }

    // Main program loop
    while(1) {
        printf("\nWelcome to the Drone Remote Control!\n");
        printf("Please enter your choice:\n");
        printf("1. Fly\n");
        printf("2. Hover\n");
        printf("3. Land\n");
        printf("4. Navigate\n");
        printf("5. Search\n");
        printf("6. Exit\n");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter flight speed (m/s): ");
                scanf("%f", &speed);
                printf("Enter flight direction (degrees): ");
                scanf("%f", &heading);
                fly(speed, heading);
                break;
            case 2:
                hover();
                break;
            case 3:
                land();
                break;
            case 4:
                printf("Enter destination latitude: ");
                scanf("%f", &latitude);
                printf("Enter destination longitude: ");
                scanf("%f", &longitude);
                navigate(0.0, 0.0, latitude, longitude);
                break;
            case 5:
                printf("Enter search speed (m/s): ");
                scanf("%f", &speed);
                printf("Enter search altitude (m): ");
                scanf("%f", &altitude);
                search(speed, altitude);
                break;
            case 6:
                printf("Exiting program...\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}