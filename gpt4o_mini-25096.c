//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define TRUE 1
#define FALSE 0

typedef struct {
    float altitude;   // Current altitude
    float x_position; // X position
    float y_position; // Y position
    int is_flying;    // Flying status
} Drone;

void init_drone(Drone *drone) {
    drone->altitude = 0.0;
    drone->x_position = 0.0;
    drone->y_position = 0.0;
    drone->is_flying = FALSE;
}

void take_off(Drone *drone) {
    if (drone->is_flying) {
        printf("The drone is already in the air.\n");
    } else {
        drone->altitude = 5.0; // Take off to 5 meters
        drone->is_flying = TRUE;
        printf("Drone taking off! Altitude: %.2fm\n", drone->altitude);
    }
}

void land(Drone *drone) {
    if (!drone->is_flying) {
        printf("The drone is already on the ground.\n");
    } else {
        drone->altitude = 0.0; // Land the drone
        drone->is_flying = FALSE;
        printf("Drone landing. Altitude: %.2fm\n", drone->altitude);
    }
}

void move_forward(Drone *drone) {
    if (drone->is_flying) {
        drone->y_position += 1.0;
        printf("Drone moving forward. New position: (%.2f, %.2f)\n", drone->x_position, drone->y_position);
    } else {
        printf("The drone is on the ground. Please take off first.\n");
    }
}

void move_backward(Drone *drone) {
    if (drone->is_flying) {
        drone->y_position -= 1.0;
        printf("Drone moving backward. New position: (%.2f, %.2f)\n", drone->x_position, drone->y_position);
    } else {
        printf("The drone is on the ground. Please take off first.\n");
    }
}

void move_left(Drone *drone) {
    if (drone->is_flying) {
        drone->x_position -= 1.0;
        printf("Drone moving left. New position: (%.2f, %.2f)\n", drone->x_position, drone->y_position);
    } else {
        printf("The drone is on the ground. Please take off first.\n");
    }
}

void move_right(Drone *drone) {
    if (drone->is_flying) {
        drone->x_position += 1.0;
        printf("Drone moving right. New position: (%.2f, %.2f)\n", drone->x_position, drone->y_position);
    } else {
        printf("The drone is on the ground. Please take off first.\n");
    }
}

void display_status(Drone *drone) {
    printf("Drone Status: \n");
    printf("Altitude: %.2fm\n", drone->altitude);
    printf("Position: (%.2f, %.2f)\n", drone->x_position, drone->y_position);
    printf("Flying: %s\n", drone->is_flying ? "Yes" : "No");
}

int getch() {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt); // Get current terminal attributes
    newt = oldt; // Copy current attributes
    newt.c_lflag &= ~(ICANON | ECHO); // Disable buffering and echo
    tcsetattr(STDIN_FILENO, TCSANOW, &newt); // Apply new attributes
    ch = getchar(); // Read a character
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt); // Restore old attributes
    return ch;
}

int main() {
    Drone drone;
    init_drone(&drone);
    
    printf("Drone Remote Control\n");
    printf("Controls:\n");
    printf("  t - Take Off\n");
    printf("  l - Land\n");
    printf("  w - Move Forward\n");
    printf("  s - Move Backward\n");
    printf("  a - Move Left\n");
    printf("  d - Move Right\n");
    printf("  r - Display Status\n");
    printf("  q - Quit\n");

    while (TRUE) {
        int choice = getch();
        
        switch (choice) {
            case 't':
                take_off(&drone);
                break;
            case 'l':
                land(&drone);
                break;
            case 'w':
                move_forward(&drone);
                break;
            case 's':
                move_backward(&drone);
                break;
            case 'a':
                move_left(&drone);
                break;
            case 'd':
                move_right(&drone);
                break;
            case 'r':
                display_status(&drone);
                break;
            case 'q':
                printf("Exiting Drone Control.\n");
                return 0;
            default:
                printf("Invalid input! Please try again.\n");
                break;
        }

        usleep(100000); // Small delay to avoid rapid prints
    }

    return 0;
}