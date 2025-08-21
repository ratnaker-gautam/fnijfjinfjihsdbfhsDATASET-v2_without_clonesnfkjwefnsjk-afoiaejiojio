//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/socket.h>

#define PORT_SCAN_DELAY 5
#define BUFFER_SIZE 1024

int main() {
    int sockfd, port, n, i, err;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in srv_addr;

    // Open a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(8));
    if (sockfd < 0) {
        perror("Error opening socket");
        exit(1);
    }

    // Set up the server address
    srv_addr.sin_family = AF_INET;
    srv_addr.sin_port = htons(8080);
    srv_addr.sin_addr.s_addr = inet_addr("192.168.1.1");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&srv_addr, sizeof(srv_addr)) < 0) {
        perror("Error connecting to server");
        exit(1);
    }

    // Scan for ports
    for (port = 1; port < 65535; port++) {
        // Send a port number
        n = write(sockfd, &port, sizeof(port));
        if (n < 0) {
            perror("Error sending port number");
            exit(1);
        }

        // Receive a response
        n = read(sockfd, buffer, BUFFER_SIZE);
        if (n < 0) {
            perror("Error receiving response");
            exit(1);
        }

        // Print the port number and its status
        printf("Port %d: ", port);
        if (strcmp(buffer, "Open") == 0) {
            printf("Open\n");
        } else {
            printf("Closed\n");
        }

        // Sleep for a while
        sleep(PORT_SCAN_DELAY);
    }

    // Close the socket
    close(sockfd);

    return 0;
}