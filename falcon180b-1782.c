//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 10
#define MAX_REQUEST_SIZE 1024

int main(int argc, char *argv[]) {
    int master_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_size;
    char buffer[MAX_REQUEST_SIZE];
    int numbytes;

    // create socket
    master_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (master_socket == 0) {
        printf("Error creating socket");
        exit(1);
    }

    // set up server address structure
    memset((char *) &server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // bind to port
    if (bind(master_socket, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding socket");
        exit(1);
    }

    // listen for incoming connections
    if (listen(master_socket, BACKLOG) < 0) {
        printf("Error listening on socket");
        exit(1);
    }

    while (1) {
        // accept connection from client
        client_size = sizeof(client_addr);
        client_socket = accept(master_socket, (struct sockaddr *) &client_addr, &client_size);
        if (client_socket < 0) {
            printf("Error accepting connection");
            exit(1);
        }

        // receive data from client
        numbytes = recv(client_socket, buffer, MAX_REQUEST_SIZE, 0);
        if (numbytes <= 0) {
            printf("Error receiving data");
            exit(1);
        }

        // send response to client
        send(client_socket, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: 1024\r\n\r\nHello, World!", strlen("HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: 1024\r\n\r\nHello, World!"), 0);

        // close connection with client
        close(client_socket);
    }

    return 0;
}