//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: random
/*
 *  Socket programming example program in a random style
 *
 *  This program creates a server socket that listens for incoming connections on port 8080.
 *  When a client connects, the server reads a message from the client and echoes it back to the client.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_MSG_SIZE 1024

int main(int argc, char *argv[]) {
    int server_fd, client_fd, num_bytes;
    char buffer[MAX_MSG_SIZE];
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);

    // create server socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("socket");
        exit(1);
    }

    // set server address and port
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // bind server socket to address and port
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    // listen for incoming connections
    if (listen(server_fd, 3) == -1) {
        perror("listen");
        exit(1);
    }

    printf("Server listening on port %d\n", 8080);

    // accept incoming connections
    client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
    if (client_fd == -1) {
        perror("accept");
        exit(1);
    }

    printf("Client connected from %s\n", inet_ntoa(client_addr.sin_addr));

    // read message from client
    num_bytes = read(client_fd, buffer, MAX_MSG_SIZE);
    if (num_bytes == -1) {
        perror("read");
        exit(1);
    }

    printf("Received message from client: %s\n", buffer);

    // echo message back to client
    if (write(client_fd, buffer, num_bytes) == -1) {
        perror("write");
        exit(1);
    }

    printf("Echoed message back to client\n");

    // close client socket
    close(client_fd);

    // close server socket
    close(server_fd);

    return 0;
}