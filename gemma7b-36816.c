//Gemma-7B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/time.h>

#define MAX_CONNECTIONS 10
#define BUFFER_SIZE 1024

typedef struct Connection {
    int sockfd;
    struct sockaddr_in client_addr;
    struct timeval timestamp;
} Connection;

Connection connections[MAX_CONNECTIONS];

void handle_connection(Connection *connection) {
    char buffer[BUFFER_SIZE];

    // Receive data from client
    int bytes_received = recvfrom(connection->sockfd, buffer, BUFFER_SIZE, 0, NULL, NULL);

    // Update connection timestamp
    connection->timestamp.tv_sec = time(NULL);
    connection->timestamp.tv_usec = 0;

    // Print data received
    printf("Received %d bytes from %s at %ld:%ld\n", bytes_received, connection->client_addr.sin_addr.s_addr, connection->timestamp.tv_sec, connection->timestamp.tv_usec);
}

int main() {
    int i, sockfd, new_sockfd;
    struct sockaddr_in server_addr, client_addr;
    struct sockaddr_in broadcast_addr;
    int broadcast_port = 50001;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(6));
    if (sockfd == -1) {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    server_addr.sin_port = htons(50000);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    for (i = 0; i < MAX_CONNECTIONS; i++) {
        new_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
        if (new_sockfd == -1) {
            perror("Error accepting connection");
            continue;
        }

        // Create a new connection structure
        connections[i].sockfd = new_sockfd;
        connections[i].client_addr = client_addr;
        connections[i].timestamp.tv_sec = time(NULL);
        connections[i].timestamp.tv_usec = 0;

        // Handle the connection
        handle_connection(&connections[i]);
    }

    return 0;
}