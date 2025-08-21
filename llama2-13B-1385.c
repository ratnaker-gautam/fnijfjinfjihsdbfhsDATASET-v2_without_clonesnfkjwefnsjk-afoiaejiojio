//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

void print_message(const char *message) {
    printf("📨 %s\n", message);
}

int main() {
    int sock;
    struct sockaddr_in server_address;
    char buffer[256];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_address.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("connection failed");
        exit(EXIT_FAILURE);
    }

    // Send a message to the server
    send(sock, "Hello, happy email client! 😊\n", 19, 0);

    // Receive a message from the server
    recv(sock, buffer, 256, 0);

    // Print the received message
    print_message(buffer);

    // Close the socket
    close(sock);

    return 0;
}