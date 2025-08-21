//MISTRAL-7B DATASET v1.0 Category: Chat server ; Style: artistic
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    char message[100];

    // Initialize socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Configure socket
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind socket to port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for connections
    if (listen(server_fd, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d\n", PORT);

    while (1) {
        // Accept new connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address,
                                 (socklen_t*)&addrlen)) < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Receive message from client
        read(new_socket, buffer, BUFFER_SIZE);
        printf("Message received: %s\n", buffer);

        // Process message
        if (strstr(buffer, "hello") != NULL) {
            strcpy(message, "Hello, beautiful soul!");
        } else if (strstr(buffer, "goodbye") != NULL) {
            strcpy(message, "Farewell, dear friend!");
        } else {
            strcpy(message, "I'm sorry, I don't understand.");
        }

        // Send message back to client
        send(new_socket, message, strlen(message), 0);

        // Close connection
        close(new_socket);
    }

    return 0;
}