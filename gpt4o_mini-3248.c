//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <signal.h>
#include <time.h>

#define MAX_COMMAND_SIZE 256
#define DRONE_NAME "EagleEye-9000"
#define DRONE_ALTITUDE_LIMIT 1000
#define DRONE_SPEED_LIMIT 50

typedef struct {
    int altitude;
    int speed;
    char command[MAX_COMMAND_SIZE];
} Drone;

Drone myDrone;

pthread_mutex_t droneLock;

void initializeDrone() {
    myDrone.altitude = 0;
    myDrone.speed = 0;
    strncpy(myDrone.command, "IDLE", MAX_COMMAND_SIZE);
    printf("%s Initialized. Ready for commands!\n", DRONE_NAME);
}

void executeCommand() {
    pthread_mutex_lock(&droneLock);
    if (strcmp(myDrone.command, "TAKEOFF") == 0) {
        myDrone.altitude = 100;
        printf("%s is taking off to altitude %d meters.\n", DRONE_NAME, myDrone.altitude);
    } else if (strcmp(myDrone.command, "LAND") == 0) {
        myDrone.altitude = 0;
        printf("%s is landing.\n", DRONE_NAME);
    } else if (strcmp(myDrone.command, "MOVE_UP") == 0) {
        if (myDrone.altitude < DRONE_ALTITUDE_LIMIT) {
            myDrone.altitude += 10;
            printf("%s climbing to altitude: %d meters.\n", DRONE_NAME, myDrone.altitude);
        } else {
            printf("%s has reached maximum altitude!\n", DRONE_NAME);
        }
    } else if (strcmp(myDrone.command, "MOVE_DOWN") == 0) {
        if (myDrone.altitude > 0) {
            myDrone.altitude -= 10;
            printf("%s descending to altitude: %d meters.\n", DRONE_NAME, myDrone.altitude);
        } else {
            printf("%s is already at ground level.\n", DRONE_NAME);
        }
    } else if (strcmp(myDrone.command, "MOVE_FORWARD") == 0) {
        myDrone.speed = 20;
        printf("%s is moving forward at speed: %d km/h.\n", DRONE_NAME, myDrone.speed);
    } else if (strcmp(myDrone.command, "STOP") == 0) {
        myDrone.speed = 0;
        printf("%s has stopped moving.\n", DRONE_NAME);
    }
    pthread_mutex_unlock(&droneLock);
}

void *inputThread(void *arg) {
    while (1) {
        char input[MAX_COMMAND_SIZE];
        printf("Enter a command for %s: ", DRONE_NAME);
        fgets(input, MAX_COMMAND_SIZE, stdin);
        input[strcspn(input, "\n")] = 0;  // Remove newline character
        pthread_mutex_lock(&droneLock);
        strncpy(myDrone.command, input, MAX_COMMAND_SIZE);
        pthread_mutex_unlock(&droneLock);
        executeCommand();
    }
    return NULL;
}

void signalHandler(int signal) {
    printf("\nShutting down %s safely...\n", DRONE_NAME);
    myDrone.altitude = 0;
    myDrone.speed = 0;
    exit(0);
}

void encryptSignal(char *signal) {
    for (int i = 0; signal[i] != '\0'; i++) {
        signal[i] ^= 0x5A;  // Simple XOR "encryption"
    }
}

void transmitSignal() {
    char commandCopy[MAX_COMMAND_SIZE];
    pthread_mutex_lock(&droneLock);
    strncpy(commandCopy, myDrone.command, MAX_COMMAND_SIZE);
    pthread_mutex_unlock(&droneLock);
    
    encryptSignal(commandCopy);
    printf("Transmitting encrypted command: %s\n", commandCopy);
}

int main() {
    signal(SIGINT, signalHandler);
    pthread_mutex_init(&droneLock, NULL);
    
    initializeDrone();

    pthread_t input_thread;
    pthread_create(&input_thread, NULL, inputThread, NULL);
    
    while (1) {
        transmitSignal();
        sleep(2); // Simulate transmission interval
    }

    pthread_mutex_destroy(&droneLock);
    return 0;
}