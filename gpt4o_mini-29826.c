//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: happy
// Happy Chat Server: server.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void chat(int new_socket) {
    char buffer[BUFFER_SIZE];
    int valread;

    printf("💬 Happy Chat Server: Ready to chat! 🎉\n");
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        valread = read(new_socket, buffer, BUFFER_SIZE);
        
        if (valread <= 0) {
            printf("❌ Connection closed by client. Bye!\n");
            break;
        }

        printf("🤖 Client says: %s\n", buffer);

        char *response = "😊 Server here! What's your next message?";
        send(new_socket, response, strlen(response), 0);
    }
    close(new_socket);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("❌ Socket creation error!");
        exit(EXIT_FAILURE);
    }

    // Attach socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("❌ Setsockopt error!");
        exit(EXIT_FAILURE);
    }

    // Setting up the address structure
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("❌ Bind failed!");
        exit(EXIT_FAILURE);
    }
    printf("😊 Server is listening on port %d... 🎊\n", PORT);

    // Start listening for connections
    if (listen(server_fd, 3) < 0) {
        perror("❌ Listen failed!");
        exit(EXIT_FAILURE);
    }

    // Accept a connection
    if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
        perror("❌ Accept failed!");
        exit(EXIT_FAILURE);
    }
    
    chat(new_socket);
    return 0;
}