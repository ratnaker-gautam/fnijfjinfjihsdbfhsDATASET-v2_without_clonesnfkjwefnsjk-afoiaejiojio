//Falcon2-11B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <netdb.h>

#define MAX_MESSAGE_LENGTH 100

int main() {
    int server_fd, client_fd, n;
    char buffer[MAX_MESSAGE_LENGTH];
    struct sockaddr_in server_address, client_address;
    struct hostent *server_host;

    // Step 1: Create a socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Step 2: Set up server address structure
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(8888);

    // Step 3: Bind socket to server address
    if (bind(server_fd, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Step 4: Start listening for connections
    if (listen(server_fd, 5) < 0) {
        perror("Error listening for connections");
        exit(1);
    }

    while (1) {
        // Step 5: Accept incoming connections
        client_fd = accept(server_fd, (struct sockaddr *)&client_address, (socklen_t*)&n);
        if (client_fd < 0) {
            perror("Error accepting connection");
            exit(1);
        }

        // Step 6: Receive data from client
        n = recv(client_fd, buffer, MAX_MESSAGE_LENGTH, 0);
        if (n <= 0) {
            perror("Error receiving data");
            exit(1);
        }

        // Step 7: Send data to client
        send(client_fd, buffer, n, 0);

        // Step 8: Close client socket
        close(client_fd);
    }

    close(server_fd);
    return 0;
}