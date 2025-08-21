//Code Llama-13B DATASET v1.0 Category: Client Server Application ; Style: interoperable
// Client Server Application Example

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Define server address and port
#define SERVER_IP "127.0.0.1"
#define SERVER_PORT 8080

// Define buffer size
#define BUFFER_SIZE 1024

// Define message format
#define MESSAGE_FORMAT "Message from Client: %s\n"

int main() {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Failed to create socket");
        exit(EXIT_FAILURE);
    }

    // Setup address structure
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);

    // Connect to server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Failed to connect to server");
        exit(EXIT_FAILURE);
    }

    // Read from stdin
    char buffer[BUFFER_SIZE];
    while (fgets(buffer, BUFFER_SIZE, stdin)) {
        // Send message to server
        send(sock, buffer, strlen(buffer), 0);

        // Receive message from server
        recv(sock, buffer, BUFFER_SIZE, 0);

        // Print message from server
        printf("Message from Server: %s", buffer);
    }

    // Close socket
    close(sock);

    return EXIT_SUCCESS;
}