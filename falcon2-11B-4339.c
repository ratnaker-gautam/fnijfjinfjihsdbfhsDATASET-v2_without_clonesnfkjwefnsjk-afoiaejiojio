//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_BUFFER 1024
#define PORT 5000

int main() {
    int server_socket, conn_socket, n;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(struct sockaddr_in);

    // Create a socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        printf("Error creating socket\n");
        return -1;
    }

    // Assign server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the address
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding to address\n");
        return -1;
    }

    // Listen for incoming connections
    listen(server_socket, 5);

    while (1) {
        // Accept a connection
        if ((conn_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len)) < 0) {
            printf("Error accepting connection\n");
            return -1;
        }

        char buffer[MAX_BUFFER];
        while ((n = recv(conn_socket, buffer, MAX_BUFFER, 0)) > 0) {
            // Send the message back to the client
            send(conn_socket, buffer, n, 0);
        }

        // Close the connection
        close(conn_socket);
    }

    close(server_socket);
    return 0;
}