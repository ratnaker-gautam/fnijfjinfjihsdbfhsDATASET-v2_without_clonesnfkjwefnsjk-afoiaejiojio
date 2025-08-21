//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define BUF_SIZE 1024

int main() {
    int server_socket, client_socket[MAX_CLIENTS];
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    char buffer[BUF_SIZE];
    int addrlen = sizeof(client_addr[0]);
    int i, num_clients = 0;

    // create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    // set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // bind server socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding socket\n");
        exit(1);
    }

    // listen on server socket
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        printf("Error listening on socket\n");
        exit(1);
    }

    // accept client connections
    while (num_clients < MAX_CLIENTS) {
        printf("Waiting for client connection...\n");
        if ((client_socket[num_clients] = accept(server_socket, (struct sockaddr *)&client_addr[num_clients], &addrlen)) < 0) {
            printf("Error accepting client connection\n");
            exit(1);
        }
        printf("Client connected with IP address: %s and port: %d\n", inet_ntoa(client_addr[num_clients].sin_addr), ntohs(client_addr[num_clients].sin_port));
        num_clients++;
    }

    // send data to all clients
    while (1) {
        printf("Enter data to send to clients: ");
        fgets(buffer, BUF_SIZE, stdin);
        for (i = 0; i < num_clients; i++) {
            send(client_socket[i], buffer, strlen(buffer), 0);
        }
    }

    // close sockets
    for (i = 0; i < num_clients; i++) {
        close(client_socket[i]);
    }
    close(server_socket);

    return 0;
}