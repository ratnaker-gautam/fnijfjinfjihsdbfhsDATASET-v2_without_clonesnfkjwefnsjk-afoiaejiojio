//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char* argv[]) {
    int server_socket, client_socket, n;
    struct sockaddr_in server_addr, client_addr;
    char buffer[256];

    // create a socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // set up the server address struct
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(5000);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // bind the socket to the address
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // listen for incoming connections
    if (listen(server_socket, 5) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    while (1) {
        // accept a connection, blocking if no connection is available
        if ((client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &n)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        // receive message from client
        bzero(buffer, 256);
        n = recv(client_socket, buffer, 256, 0);

        // send message to client
        bzero(buffer, 256);
        sprintf(buffer, "Hello from server!");
        send(client_socket, buffer, strlen(buffer), 0);

        // close connection
        close(client_socket);
    }

    close(server_socket);
    return 0;
}