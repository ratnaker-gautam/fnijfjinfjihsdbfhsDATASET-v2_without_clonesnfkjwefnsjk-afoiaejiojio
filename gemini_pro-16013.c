//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

// Define the command codes
#define COMMAND_TAKEOFF 1
#define COMMAND_LAND 2
#define COMMAND_UP 3
#define COMMAND_DOWN 4
#define COMMAND_LEFT 5
#define COMMAND_RIGHT 6
#define COMMAND_FORWARD 7
#define COMMAND_BACKWARD 8
#define COMMAND_ROTATE_LEFT 9
#define COMMAND_ROTATE_RIGHT 10
#define COMMAND_FLIP 11
#define COMMAND_CALIBRATE 12

// Define the socket path
#define SOCKET_PATH "/tmp/drone_remote_control.sock"

int main(int argc, char **argv) {
    // Create a socket
    int sock = socket(AF_UNIX, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket() failed");
        exit(EXIT_FAILURE);
    }

    // Connect to the socket
    struct sockaddr_un addr;
    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, SOCKET_PATH, sizeof(addr.sun_path) - 1);
    if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("connect() failed");
        exit(EXIT_FAILURE);
    }

    // Read the welcome message
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, sizeof(buffer));
    if (read(sock, buffer, BUFFER_SIZE) == -1) {
        perror("read() failed");
        exit(EXIT_FAILURE);
    }
    printf("%s\n", buffer);

    // Send a command
    int command;
    while (1) {
        printf("Enter a command (1-12): ");
        scanf("%d", &command);

        // Send the command to the drone
        if (write(sock, &command, sizeof(command)) == -1) {
            perror("write() failed");
            exit(EXIT_FAILURE);
        }

        // Read the response from the drone
        memset(buffer, 0, sizeof(buffer));
        if (read(sock, buffer, BUFFER_SIZE) == -1) {
            perror("read() failed");
            exit(EXIT_FAILURE);
        }
        printf("%s\n", buffer);
    }

    // Close the socket
    close(sock);

    return EXIT_SUCCESS;
}