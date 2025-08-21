//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main() {
    int master_socket, client_socket[MAX_CLIENTS], addrlen, new_socket;
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    char buffer[BUFFER_SIZE];
    int opt = 1;
    int i;

    // Create socket
    master_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (master_socket == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set options on the socket
    if (setsockopt(master_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    // Initialize server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(master_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(master_socket, MAX_CLIENTS) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    addrlen = sizeof(client_addr[0]);
    printf("Server is running on port %d\n", PORT);

    while (1) {
        // Accept a new connection
        new_socket = accept(master_socket, (struct sockaddr *)&client_addr[0], (socklen_t*)&addrlen);
        if (new_socket == -1) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        // Add the new socket to the list of clients
        for (i = 0; i < MAX_CLIENTS; i++) {
            if (client_socket[i] == -1) {
                client_socket[i] = new_socket;
                break;
            }
        }

        // Notify all connected clients
        send(client_socket[0], "New client connected\n", strlen("New client connected\n"), 0);
    }

    return 0;
}