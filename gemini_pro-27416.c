//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <pthread.h>
#include <signal.h>

// Robot movement control commands
#define FORWARD 'w'
#define BACKWARD 's'
#define LEFT 'a'
#define RIGHT 'd'
#define STOP 'q'

// Robot movement speed
#define SPEED 10

// Server and client ports
#define SERVER_PORT 5000
#define CLIENT_PORT 5001

// Robot movement thread
void *robot_movement(void *args)
{
    int client_sock = *(int *)args;
    char command;

    while (1) {
        // Receive command from client
        recv(client_sock, &command, 1, 0);

        // Execute command
        switch (command) {
            case FORWARD:
                printf("Moving forward...\n");
                break;
            case BACKWARD:
                printf("Moving backward...\n");
                break;
            case LEFT:
                printf("Turning left...\n");
                break;
            case RIGHT:
                printf("Turning right...\n");
                break;
            case STOP:
                printf("Stopping...\n");
                break;
        }

        // Send confirmation to client
        send(client_sock, &command, 1, 0);
    }

    return NULL;
}

// Main function
int main()
{
    int server_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    pthread_t thread;

    // Create server socket
    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock == -1) {
        perror("socket()");
        return -1;
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(SERVER_PORT);

    // Bind server socket to address
    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind()");
        return -1;
    }

    // Listen for incoming connections
    if (listen(server_sock, 5) == -1) {
        perror("listen()");
        return -1;
    }

    // Accept incoming connection
    client_sock = accept(server_sock, (struct sockaddr *)&client_addr, (socklen_t *)sizeof(client_addr));
    if (client_sock == -1) {
        perror("accept()");
        return -1;
    }

    // Create robot movement thread
    if (pthread_create(&thread, NULL, robot_movement, &client_sock) != 0) {
        perror("pthread_create()");
        return -1;
    }

    // Keep server running
    while (1) {
        sleep(1);
    }

    // Close sockets
    close(server_sock);
    close(client_sock);

    return 0;
}