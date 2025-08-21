//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: Linus Torvalds
// Linus' Salty Drone Control Epicness

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <pthread.h>

// Define some handy constants
#define PORT 1337
#define BUFF_SIZE 1024

// Declare our trusty drone control thread
pthread_t drone_control_thread;

// Define some funky drone maneuvers
typedef enum {
    TAKEOFF,
    LAND,
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT,
    FLIP,
    ROTATE
} DroneManeuver;

// Craft our efficient drone control protocol messages
typedef struct {
    DroneManeuver maneuver;
    float speed;
    float duration;
} DroneControlMessage;

// Spin up a new thread to control our drone remotely
void* drone_control_loop(void* args) {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFF_SIZE];
    DroneControlMessage msg;
    
    // Set up our socket for remote drone control
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        return NULL;
    }
    
    // Initialize the server address and connect
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        return NULL;
    }
    
    // Endless loop to receive and execute drone control commands
    while (true) {
        // Read a control message from the remote server
        if (recv(sockfd, &msg, sizeof(msg), 0) <= 0) {
            perror("Message reception failed");
            break;
        }
        
        // Perform the requested drone maneuver
        switch (msg.maneuver) {
            case TAKEOFF:
                printf("Drone taking off with speed %f for %f seconds\n", msg.speed, msg.duration);
                break;
            case LAND:
                printf("Drone landing\n");
                break;
            case FORWARD:
                printf("Drone flying forward with speed %f for %f seconds\n", msg.speed, msg.duration);
                break;
            case BACKWARD:
                printf("Drone flying backward with speed %f for %f seconds\n", msg.speed, msg.duration);
                break;
            case LEFT:
                printf("Drone turning left with speed %f for %f seconds\n", msg.speed, msg.duration);
                break;
            case RIGHT:
                printf("Drone turning right with speed %f for %f seconds\n", msg.speed, msg.duration);
                break;
            case FLIP:
                printf("Drone flipping\n");
                break;
            case ROTATE:
                printf("Drone rotating with speed %f for %f seconds\n", msg.speed, msg.duration);
                break;
            default:
                printf("Invalid drone maneuver received\n");
                break;
        }
    }
    
    // Clean up after ourselves
    close(sockfd);
    return NULL;
}

// Our main function to kickstart the drone control party
int main(int argc, char** argv) {
    // Initialize the thread to control our drone remotely
    if (pthread_create(&drone_control_thread, NULL, drone_control_loop, NULL) != 0) {
        perror("Thread creation failed");
        return EXIT_FAILURE;
    }
    
    // Keep the main thread alive so the drone control thread doesn't die alone
    while (true) {
        sleep(1);
    }
    
    // Join the drone control thread when we're ready to quit
    pthread_join(drone_control_thread, NULL);
    return EXIT_SUCCESS;
}