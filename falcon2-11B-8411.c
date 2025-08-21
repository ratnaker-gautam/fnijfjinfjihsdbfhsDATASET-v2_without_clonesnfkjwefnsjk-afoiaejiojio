//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

int main(int argc, char* argv[]) {
    int serverfd, clientfd, port;
    int opt = 1;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];

    // Step 1: Initialize the server socket
    serverfd = socket(AF_INET, SOCK_STREAM, 0);
    if (serverfd < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Step 2: Set the address of the server
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);
    if (bind(serverfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        exit(1);
    }

    // Step 3: Listen to incoming connections
    if (listen(serverfd, 5) < 0) {
        perror("Listen failed");
        exit(1);
    }

    printf("Server listening on port 8080...\n");

    while (1) {
        // Step 4: Accept a client connection
        clientfd = accept(serverfd, (struct sockaddr*)&client_addr, (socklen_t*)&port);
        if (clientfd < 0) {
            perror("Accept failed");
            exit(1);
        }

        // Step 5: Read data from the client
        printf("Received data from client: %s\n", buffer);

        // Step 6: Write data to the server
        write(clientfd, buffer, strlen(buffer));
        close(clientfd);
    }

    close(serverfd);
    return 0;
}