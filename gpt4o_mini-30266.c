//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define UP 'w'
#define DOWN 's'
#define LEFT 'a'
#define RIGHT 'd'
#define TAKE_OFF 't'
#define LAND 'l'
#define QUIT 'q'

struct Drone {
    int altitude;
    int x;
    int y;
    int isFlying;
};

void printStatus(struct Drone *drone) {
    printf("\nDrone Status:\n");
    printf("Altitude: %d\n", drone->altitude);
    printf("Position: (%d, %d)\n", drone->x, drone->y);
    printf("Status: %s\n", drone->isFlying ? "Flying" : "Landed");
}

void takeOff(struct Drone *drone) {
    if (!drone->isFlying) {
        drone->isFlying = 1;
        drone->altitude = 1;
        printf("\nDrone Taking Off!\n");
    } else {
        printf("\nDrone is already in the air!\n");
    }
}

void land(struct Drone *drone) {
    if (drone->isFlying) {
        drone->isFlying = 0;
        drone->altitude = 0;
        printf("\nDrone Landing!\n");
    } else {
        printf("\nDrone is already landed!\n");
    }
}

void moveUp(struct Drone *drone) {
    if (drone->isFlying) {
        drone->altitude++;
        printf("\nDrone moved up! Altitude: %d\n", drone->altitude);
    } else {
        printf("\nDrone must be in the air to move up!\n");
    }
}

void moveDown(struct Drone *drone) {
    if (drone->isFlying && drone->altitude > 0) {
        drone->altitude--;
        printf("\nDrone moved down! Altitude: %d\n", drone->altitude);
    } else {
        printf("\nDrone must be in the air to move down!\n");
    }
}

void moveLeft(struct Drone *drone) {
    if (drone->isFlying) {
        drone->x--;
        printf("\nDrone moved left! New Position: (%d, %d)\n", drone->x, drone->y);
    } else {
        printf("\nDrone must be in the air to move left!\n");
    }
}

void moveRight(struct Drone *drone) {
    if (drone->isFlying) {
        drone->x++;
        printf("\nDrone moved right! New Position: (%d, %d)\n", drone->x, drone->y);
    } else {
        printf("\nDrone must be in the air to move right!\n");
    }
}

int getch() {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

int main() {
    struct Drone drone = {0, 0, 0, 0};
    char command;

    printf("=== Retro Drone Remote Control ===\n");
    printf("Controls:\n");
    printf("[t] Take Off\n");
    printf("[l] Land\n");
    printf("[w] Up\n");
    printf("[s] Down\n");
    printf("[a] Left\n");
    printf("[d] Right\n");
    printf("[q] Quit\n");
    printStatus(&drone);

    while (1) {
        command = getch();

        switch (command) {
            case TAKE_OFF:
                takeOff(&drone);
                break;
            case LAND:
                land(&drone);
                break;
            case UP:
                moveUp(&drone);
                break;
            case DOWN:
                moveDown(&drone);
                break;
            case LEFT:
                moveLeft(&drone);
                break;
            case RIGHT:
                moveRight(&drone);
                break;
            case QUIT:
                printf("\nExiting program. Goodbye!\n");
                exit(0);
            default:
                printf("\nUnknown command! Please try again.\n");
        }
        printStatus(&drone);
    }

    return 0;
}