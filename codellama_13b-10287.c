//Code Llama-13B DATASET v1.0 Category: Networking ; Style: expert-level
/*
 * Example C Networking Program
 *
 * This program demonstrates how to create a simple TCP server that
 * listens for incoming connections and echoes back any received data.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080 // port number to listen on
#define BACKLOG 10 // maximum number of pending connections

int main(int argc, char *argv[]) {
    // create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        exit(1);
    }

    // set the address of the server
    struct sockaddr_in server;
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    // bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind() failed");
        exit(1);
    }

    // listen for incoming connections
    if (listen(sock, BACKLOG) < 0) {
        perror("listen() failed");
        exit(1);
    }

    // accept incoming connections
    while (1) {
        // create a new socket for the incoming connection
        int client_sock = accept(sock, NULL, NULL);
        if (client_sock < 0) {
            perror("accept() failed");
            continue;
        }

        // echo back any received data
        while (1) {
            char buffer[1024];
            int n = recv(client_sock, buffer, sizeof(buffer), 0);
            if (n < 0) {
                perror("recv() failed");
                break;
            }
            if (n == 0) {
                break;
            }
            printf("Received %d bytes from client\n", n);
            send(client_sock, buffer, n, 0);
        }

        // close the socket
        close(client_sock);
    }

    // close the socket
    close(sock);

    return 0;
}