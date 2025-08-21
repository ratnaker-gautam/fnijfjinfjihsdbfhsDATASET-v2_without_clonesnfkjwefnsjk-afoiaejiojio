//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdbool.h>
#include <signal.h>
#include <termios.h>
#include <fcntl.h>

#define BUFFER_SIZE 1024

// A struct to hold the state of the drone
typedef struct {
    bool isFlying;
    float altitude;
    int speed;
    char direction[10];
} DroneStatus;

// Function prototypes
void initializeDrone(DroneStatus *drone);
void takeOff(DroneStatus *drone);
void land(DroneStatus *drone);
void changeAltitude(DroneStatus *drone, float change);
void changeSpeed(DroneStatus *drone, int speed);
void changeDirection(DroneStatus *drone, const char *direction);
void printStatus(const DroneStatus *drone);
void signalHandler(int signum);
int kbhit(void);
int getch(void);

volatile sig_atomic_t running = 1;

// Signal handler to gracefully exit
void signalHandler(int signum) {
    running = 0;
}

int main() {
    // Set up signal handling
    signal(SIGINT, signalHandler);
    
    DroneStatus drone;
    initializeDrone(&drone);

    printf("Drone Remote Control Initialized. Use WASD for control and Q to quit.\n");

    while (running) {
        printStatus(&drone);
        usleep(100000);  // Sleep for 100 ms
        
        if (kbhit()) {
            char cmd = getch();
            
            switch (cmd) {
                case 'w': 
                    takeOff(&drone);
                    break;
                case 'a':
                    changeDirection(&drone, "left");
                    break;
                case 'd':
                    changeDirection(&drone, "right");
                    break;
                case 's':
                    land(&drone);
                    break;
                case 'u':
                    changeAltitude(&drone, 1.0);
                    break;    
                case 'j':
                    changeAltitude(&drone, -1.0);
                    break;
                case '1':
                    changeSpeed(&drone, 10);
                    break;
                case '2':
                    changeSpeed(&drone, 20);
                    break;
                case '3':
                    changeSpeed(&drone, 30);
                    break;
                case 'q':
                    running = 0;  // Exit program
                    break;
                default:
                    printf("Unknown command!\n");
                    break;
            }
        }
    }
    
    printf("Shutting down drone...\n");
    return 0;
}

void initializeDrone(DroneStatus *drone) {
    drone->isFlying = false;
    drone->altitude = 0.0;
    drone->speed = 0;
    strcpy(drone->direction, "hover");
}

void takeOff(DroneStatus *drone) {
    if (!drone->isFlying) {
        drone->isFlying = true;
        printf("Drone taking off!\n");
    } else {
        printf("Drone is already in the air.\n");
    }
}

void land(DroneStatus *drone) {
    if (drone->isFlying) {
        drone->isFlying = false;
        drone->altitude = 0.0;
        printf("Drone landing.\n");
    } else {
        printf("Drone is already on the ground.\n");
    }
}

void changeAltitude(DroneStatus *drone, float change) {
    if (drone->isFlying) {
        drone->altitude += change;
        if (drone->altitude < 0.0) {
            drone->altitude = 0.0;
        }
        printf("Altitude changed to %.2f meters.\n", drone->altitude);
    } else {
        printf("Cannot change altitude while the drone is on the ground.\n");
    }
}

void changeSpeed(DroneStatus *drone, int speed) {
    if (drone->isFlying) {
        drone->speed = speed;
        printf("Speed changed to %d.\n", drone->speed);
    } else {
        printf("Cannot change speed while the drone is on the ground.\n");
    }
}

void changeDirection(DroneStatus *drone, const char *direction) {
    if (drone->isFlying) {
        strcpy(drone->direction, direction);
        printf("Direction changed to %s.\n", drone->direction);
    } else {
        printf("Cannot change direction while the drone is on the ground.\n");
    }
}

void printStatus(const DroneStatus *drone) {
    printf("Drone Status: %s | Altitude: %.2f m | Speed: %d | Direction: %s\n",
           drone->isFlying ? "Flying" : "Land", drone->altitude, drone->speed, drone->direction);
}

// Function to detect if a key was pressed
int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int re = 0;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    if (read(STDIN_FILENO, &ch, 1) == 1) {
        re = 1;
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    return re;
}

// Function to get a character without requiring the Enter key
int getch(void) {
    int ch;
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}