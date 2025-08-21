//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: Romeo and Juliet
// Romeo and Juliet Socket Programming Example

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        printf("Failed to create socket\n");
        return -1;
    }

    // Set the socket address and port
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(5000);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        printf("Failed to connect to the server\n");
        return -1;
    }

    // Send a message to the server
    char message[] = "Hello, Romeo!";
    if (send(sock, message, strlen(message), 0) < 0) {
        printf("Failed to send the message\n");
        return -1;
    }

    // Receive a message from the server
    char buffer[1024];
    memset(buffer, 0, 1024);
    if (recv(sock, buffer, 1024, 0) < 0) {
        printf("Failed to receive the message\n");
        return -1;
    }
    printf("Received message from the server: %s\n", buffer);

    // Close the socket
    close(sock);

    return 0;
}