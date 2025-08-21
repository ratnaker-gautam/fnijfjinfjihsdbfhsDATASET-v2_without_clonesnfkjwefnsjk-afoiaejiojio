//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAXLINE 1024

int main(int argc, char *argv[]) {
    int serverfd, clientfd, n;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAXLINE];

    // Create socket
    if ((serverfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Assign server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8888); // Example port
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind server address
    if (bind(serverfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for client connections
    if (listen(serverfd, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Chat Server is ready to receive...\n");

    // Accept incoming connections
    while (1) {
        if ((clientfd = accept(serverfd, (struct sockaddr *)&client_addr, (socklen_t*)&n)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        // Receive message from client
        if (read(clientfd, buffer, MAXLINE) < 0) {
            perror("read");
            exit(EXIT_FAILURE);
        }

        // Print received message
        printf("Client: %s\n", buffer);

        // Send response to client
        n = sprintf(buffer, "Hello, %s! Welcome to our Chat Server.", buffer);
        write(clientfd, buffer, strlen(buffer));
    }

    return 0;
}