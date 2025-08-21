//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define MAX_CLIENTS 10

int main() {
    int server_socket, new_socket, portno, n;
    struct sockaddr_in serv_addr, cli_addr;
    int addrlen = sizeof(cli_addr);

    // Create a socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        printf("Socket creation error\n");
        return 1;
    }

    // Set up server address struct
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    // Bind the socket to the port
    if (bind(server_socket, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        printf("Binding error\n");
        return 1;
    }

    // Start listening
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        printf("Listen error\n");
        return 1;
    }

    while (1) {
        printf("Waiting for connection...\n");

        // Accept the connection
        if ((new_socket = accept(server_socket, (struct sockaddr *) &cli_addr, &addrlen)) < 0) {
            printf("Accept error\n");
            return 1;
        }

        // Handle each connection
        printf("New connection from %s\n", inet_ntoa(cli_addr.sin_addr));
        printf("Number of clients: %d\n", MAX_CLIENTS);

        char buffer[1024];
        bzero(buffer, 1024);

        // Receive message from client
        if (recv(new_socket, buffer, sizeof(buffer), 0) < 0) {
            printf("Receive error\n");
            close(new_socket);
            continue;
        }

        // Send response back to client
        if (send(new_socket, "Hello, client! ", sizeof("Hello, client! "), 0) < 0) {
            printf("Send error\n");
            close(new_socket);
            continue;
        }

        printf("Received message: %s\n", buffer);

        close(new_socket);
    }

    close(server_socket);
    return 0;
}