//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define BUFFER_SIZE 1024

int main() {
    int server_socket, client_socket[MAX_CLIENTS];
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    char buffer[BUFFER_SIZE];
    int addrlen = sizeof(client_addr[0]);
    int num_clients = 0;

    // Create server socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind server socket to address
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    // Listen on server socket
    if (listen(server_socket, MAX_CLIENTS) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Server listening on port %d\n", PORT);

    while (1) {
        // Accept client connections
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (client_socket[i] == 0) {
                if ((client_socket[i] = accept(server_socket, (struct sockaddr*)&client_addr[i], (socklen_t*)&addrlen)) == 0) {
                    printf("Error accepting connection\n");
                    exit(1);
                }
                printf("Client %d connected\n", i+1);
                num_clients++;
                break;
            }
        }

        // Receive data from clients
        for (int i = 0; i < num_clients; i++) {
            memset(buffer, 0, BUFFER_SIZE);
            if (recv(client_socket[i], buffer, BUFFER_SIZE, 0) <= 0) {
                printf("Client %d disconnected\n", i+1);
                close(client_socket[i]);
                client_socket[i] = 0;
                num_clients--;
                break;
            }
            printf("Client %d sent: %s\n", i+1, buffer);
        }
    }

    return 0;
}