//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX 65535
#define PACKET_SIZE 1024

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server;
    char buffer[PACKET_SIZE];
    int port;
    int result;

    // Check if the user entered a valid IP address
    if (argc < 2) {
        printf("Error: Please enter an IP address.\n");
        return 1;
    }

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error: Could not create socket.\n");
        return 1;
    }

    // Initialize the server structure
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    inet_pton(AF_INET, argv[1], &server.sin_addr);

    // Scan all ports
    for (port = 1; port <= MAX; port++) {
        // Set the port number in the server structure
        server.sin_port = htons(port);

        // Connect to the port
        result = connect(sock, (struct sockaddr *)&server, sizeof(server));

        // Check if the connection was successful
        if (result!= -1) {
            printf("Port %d is open.\n", port);
            close(sock);
            sock = socket(AF_INET, SOCK_STREAM, 0);
            if (sock == -1) {
                printf("Error: Could not create socket.\n");
                return 1;
            }
        } else {
            // If the connection failed, the port is closed
            printf("Port %d is closed.\n", port);
        }
    }

    close(sock);
    return 0;
}