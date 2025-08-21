//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket creation failed");
        return 1;
    }

    // Create a new address structure
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    // Bind the socket to the address
    if (bind(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) == -1) {
        perror("bind failed");
        return 1;
    }

    // Listen for connections
    listen(sockfd, 5);

    while (1) {
        int client_sockfd = accept(sockfd, NULL, NULL);
        if (client_sockfd == -1) {
            perror("accept failed");
            return 1;
        }

        // Receive data from the client
        char buffer[256];
        recv(client_sockfd, buffer, sizeof(buffer), 0);

        // Send a response back to the client
        send(client_sockfd, "Hello from the server!", strlen("Hello from the server!") + 1, 0);

        // Close the client socket
        close(client_sockfd);
    }

    close(sockfd);
    return 0;
}