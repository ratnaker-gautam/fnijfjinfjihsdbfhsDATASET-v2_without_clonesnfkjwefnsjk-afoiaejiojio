//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main() {
    int sock, port;
    struct sockaddr_in server_addr;
    char buffer[256];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set the port range to scan
    port = 0;
    while (port <= PORT_RANGE) {
        // Create a server address with the current port
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(port);
        server_addr.sin_addr.s_addr = INADDR_ANY;

        // Connect to the server
        if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            perror("Connection failed");
            continue;
        }

        // Send a happy message
        strcpy(buffer, "Hello, world! 😊");
        send(sock, buffer, strlen(buffer), 0);

        // Receive a response (if any)
        recv(sock, buffer, 256, 0);

        // Print the response (if any)
        if (buffer[0] != '\0') {
            printf("Received message: %s\n", buffer);
        }

        // Increment the port
        port++;
    }

    // Close the socket
    close(sock);

    return 0;
}