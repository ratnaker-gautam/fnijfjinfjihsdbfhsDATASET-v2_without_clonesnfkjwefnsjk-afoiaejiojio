//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CONNECTIONS 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    // Initialize socket
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket < 0) {
        perror("socket error");
        exit(EXIT_FAILURE);
    }

    // Set up server address and port
    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(5000);

    // Bind socket to server address and port
    if (bind(serverSocket, (struct sockaddr *) &address, sizeof(address)) < 0) {
        perror("bind error");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    listen(serverSocket, MAX_CONNECTIONS);

    while (1) {
        // Accept new connection
        struct sockaddr_in clientAddress;
        socklen_t clientLength = sizeof(clientAddress);
        int clientSocket = accept(serverSocket, (struct sockaddr *) &clientAddress, &clientLength);
        if (clientSocket < 0) {
            perror("accept error");
            exit(EXIT_FAILURE);
        }

        // Receive message from client
        char buffer[BUFFER_SIZE];
        memset(buffer, '\0', BUFFER_SIZE);
        bzero(buffer, BUFFER_SIZE);
        ssize_t bytesReceived = recv(clientSocket, buffer, BUFFER_SIZE, 0);
        if (bytesReceived < 0) {
            perror("recv error");
            exit(EXIT_FAILURE);
        }

        // Send message to other clients
        printf("Message from client %s: %s\n", inet_ntoa(clientAddress.sin_addr), buffer);
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            send(clientSocket, buffer, BUFFER_SIZE, 0);
        }

        // Close connection
        close(clientSocket);
    }

    return 0;
}