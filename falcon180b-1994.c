//Falcon-180B DATASET v1.0 Category: Networking ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BACKLOG 5
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main() {
    int server_socket, new_socket, client_socket[MAX_CLIENTS], max_socket, addrlen;
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    char buffer[BUFFER_SIZE];
    int opt = 1;
    int i;

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set options on the socket
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    // Initialize server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, BACKLOG) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Sherlock Holmes is listening on port %d...\n", PORT);

    addrlen = sizeof(client_addr[0]);

    // Accept a connection
    if ((new_socket = accept(server_socket, (struct sockaddr *)&client_addr[0], &addrlen)) < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    printf("Connection accepted from %s:%d\n", inet_ntoa(client_addr[0].sin_addr), ntohs(client_addr[0].sin_port));

    // Add the new socket to the list of clients
    for (i = 0; i < MAX_CLIENTS; i++) {
        if (client_socket[i] == 0) {
            client_socket[i] = new_socket;
            break;
        }
    }

    // Update max_socket if necessary
    if (i == MAX_CLIENTS) {
        printf("Maximum number of clients reached\n");
    } else {
        if (i > max_socket) {
            max_socket = i;
        }
    }

    // Receive data from client
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        if (recv(new_socket, buffer, BUFFER_SIZE, 0) <= 0) {
            perror("recv");
            exit(EXIT_FAILURE);
        }
        printf("Received message from %s:%d - %s\n", inet_ntoa(client_addr[0].sin_addr), ntohs(client_addr[0].sin_port), buffer);

        // Send response back to client
        if (send(new_socket, "Response from Sherlock Holmes", strlen("Response from Sherlock Holmes"), 0) <= 0) {
            perror("send");
            exit(EXIT_FAILURE);
        }
    }

    // Close the socket
    close(new_socket);

    return 0;
}