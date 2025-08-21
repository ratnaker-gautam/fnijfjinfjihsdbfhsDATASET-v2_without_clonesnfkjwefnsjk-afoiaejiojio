//Falcon-180B DATASET v1.0 Category: Networking ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int server_socket, client_socket[MAX_CLIENTS], max_clients = 0;
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    int addrlen = sizeof(struct sockaddr_in);
    char buffer[BUFFER_SIZE];
    int bytes_received;

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Initialize server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind socket to address and port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) == -1) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port 8080\n");

    while (1) {
        // Accept a new connection
        if ((bytes_received = recvfrom(server_socket, buffer, BUFFER_SIZE, 0, NULL, NULL)) <= 0) {
            if (bytes_received == -1) {
                perror("recvfrom failed");
            } else {
                printf("Connection closed by client\n");
            }
            close(server_socket);
            exit(EXIT_FAILURE);
        }

        // Echo message back to client
        sendto(server_socket, buffer, bytes_received, 0, (struct sockaddr *)&server_addr, sizeof(server_addr));
    }

    return 0;
}