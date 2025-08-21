//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main() {
    // Create a socket for TCP connections
    int sockfd;
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        exit(1);
    }

    // Set up the address struct for the server
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(1234);

    // Bind the socket to the address struct
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind failed");
        exit(1);
    }

    // Start listening for incoming connections
    if (listen(sockfd, 3) == -1) {
        perror("listen failed");
        exit(1);
    }

    // Accept incoming connections and print a message when a connection is made
    int client_sockfd;
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    while (1) {
        client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_sockfd == -1) {
            perror("accept failed");
            exit(1);
        }

        // Receive data from the client
        char buffer[256];
        memset(buffer, 0, sizeof(buffer));
        read(client_sockfd, buffer, sizeof(buffer) - 1);
        printf("Client: %s\n", buffer);

        // Send a message back to the client
        write(client_sockfd, "Server: Hello, world!\n", 20);

        // Close the connection
        close(client_sockfd);
    }

    return 0;
}