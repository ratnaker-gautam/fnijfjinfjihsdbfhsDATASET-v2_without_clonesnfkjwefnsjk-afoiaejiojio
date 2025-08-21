//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(int argc, char *argv[]) {
    int sock = 0, port = 0;
    struct sockaddr_in server_addr;
    char buffer[1024];

    // Check if there are any command line arguments
    if (argc < 2) {
        printf("Usage: %s <IP_ADDRESS>\n", argv[0]);
        return 1;
    }

    // Initialize the socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        return 2;
    }

    // Set the IP address and port number
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(0); // 0 is a random port
    inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        return 3;
    }

    // Send a request to the server to listen for incoming connections
    send(sock, "LISTEN", 6, 0);

    // Loop through the port range and perform a connect() on each port
    for (port = 1; port <= PORT_RANGE; port++) {
        // Set the destination address to the server's IP address and port number
        server_addr.sin_port = htons(port);

        // Perform a connect() on the current port
        if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            // If the connect() fails, print an error message
            perror("Connect failed");
            continue;
        }

        // Receive data from the server
        recv(sock, buffer, 1024, 0);

        // Print the received data
        printf("Received data from port %d: %s\n", port, buffer);

        // Close the connection
        close(sock);
    }

    // Close the socket
    close(sock);

    return 0;
}