//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <termios.h>
#include <fcntl.h>

#define UP 'w'
#define DOWN 's'
#define LEFT 'a'
#define RIGHT 'd'
#define TAKEOFF 't'
#define LAND 'l'
#define EMERGENCY 'e'
#define EXIT 'x'

int drone_status = 0; // 0: on ground, 1: flying
int keep_running = 1;

void intHandler(int dummy) {
    keep_running = 0;
}

void init_terminal() {
    struct termios new_settings;
    tcgetattr(STDIN_FILENO, &new_settings);
    new_settings.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_settings);
}

void reset_terminal() {
    struct termios new_settings;
    tcgetattr(STDIN_FILENO, &new_settings);
    new_settings.c_lflag |= (ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_settings);
}

int getch() {
    int c = getchar();
    return c;
}

void display_status() {
    if (drone_status == 1) {
        printf("Drone is in the air, performing operations.\n");
    } else {
        printf("Drone is on the ground, please take off.\n");
    }
}

void take_off() {
    if (drone_status == 0) {
        printf("Taking off...\n");
        drone_status = 1;
        display_status();
    } else {
        printf("Drone is already flying!\n");
    }
}

void land() {
    if (drone_status == 1) {
        printf("Landing...\n");
        drone_status = 0;
        display_status();
    } else {
        printf("Drone is already on the ground!\n");
    }
}

void emergency_land() {
    printf("Emergency landing initiated!\n");
    drone_status = 0;
    display_status();
}

void move_drone(char direction) {
    switch (direction) {
        case UP:
            if (drone_status == 1) {
                printf("Drone is moving up!\n");
            } else {
                printf("Cannot move up, drone is on the ground!\n");
            }
            break;
        case DOWN:
            if (drone_status == 1) {
                printf("Drone is moving down!\n");
            } else {
                printf("Cannot move down, drone is on the ground!\n");
            }
            break;
        case LEFT:
            if (drone_status == 1) {
                printf("Drone is moving left!\n");
            } else {
                printf("Cannot move left, drone is on the ground!\n");
            }
            break;
        case RIGHT:
            if (drone_status == 1) {
                printf("Drone is moving right!\n");
            } else {
                printf("Cannot move right, drone is on the ground!\n");
            }
            break;
        default:
            printf("Invalid direction!\n");
            break;
    }
}

void display_menu() {
    printf("Drone Remote Control:\n");
    printf("Press 't' to take off\n");
    printf("Press 'l' to land\n");
    printf("Press 'w' to move up\n");
    printf("Press 's' to move down\n");
    printf("Press 'a' to move left\n");
    printf("Press 'd' to move right\n");
    printf("Press 'e' for emergency landing\n");
    printf("Press 'x' to exit\n");
    display_status();
}

int main() {
    signal(SIGINT, intHandler);
    init_terminal();
    
    printf("Starting Drone Remote Control...\n");

    while (keep_running) {
        display_menu();

        int key = getch();

        switch (key) {
            case TAKEOFF:
                take_off();
                break;
            case LAND:
                land();
                break;
            case UP:
                move_drone(UP);
                break;
            case DOWN:
                move_drone(DOWN);
                break;
            case LEFT:
                move_drone(LEFT);
                break;
            case RIGHT:
                move_drone(RIGHT);
                break;
            case EMERGENCY:
                emergency_land();
                break;
            case EXIT:
                keep_running = 0;
                printf("Exiting Drone Control...\n");
                break;
            default:
                printf("Invalid command, please try again.\n");
                break;
        }

        sleep(1);
    }

    reset_terminal();

    return 0;
}