//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <sys/time.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024
#define TIMEOUT 5

int main(int argc, char *argv[]) {
    int listen_socket, client_socket, max_socket, new_socket, addrlen;
    struct sockaddr_in server_addr, client_addr;
    int opt = TRUE;
    char buffer[BUFFER_SIZE];
    fd_set master_socket, read_socket;
    int max_sd, sd;
    struct timeval timeout;

    printf("TCP Server started on port %d\n", PORT);

    // Create socket
    listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set options on the socket
    setsockopt(listen_socket, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt));
    setsockopt(listen_socket, SOL_SOCKET, SO_KEEPALIVE, (char *)&opt, sizeof(opt));

    // Bind the socket to an address and port
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(listen_socket, BACKLOG) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    FD_ZERO(&master_socket);
    FD_ZERO(&read_socket);

    FD_SET(listen_socket, &master_socket);
    max_socket = listen_socket;

    while (TRUE) {
        read_socket = master_socket;
        timeout.tv_sec = TIMEOUT;
        timeout.tv_usec = 0;

        if (select(max_socket + 1, &read_socket, NULL, NULL, &timeout) == -1) {
            printf("Error with select()\n");
            exit(1);
        }

        for (sd = 0; sd <= max_socket; sd++) {
            if (FD_ISSET(sd, &read_socket)) {
                if (sd == listen_socket) {
                    // Accept a new connection
                    addrlen = sizeof(client_addr);
                    new_socket = accept(listen_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen);

                    if (new_socket == -1) {
                        printf("Error accepting new connection\n");
                        exit(1);
                    }

                    printf("New client connected on socket %d\n", new_socket);

                    FD_SET(new_socket, &master_socket);
                    max_socket = new_socket;

                } else {
                    // Receive data from client
                    if (recv(sd, buffer, BUFFER_SIZE, 0) == 0) {
                        // Connection closed by client
                        printf("Client disconnected on socket %d\n", sd);
                        close(sd);
                        FD_CLR(sd, &master_socket);
                    } else {
                        // Data received from client
                        printf("Received %d bytes from client on socket %d\n", strlen(buffer), sd);
                    }
                }
            }
        }
    }

    return 0;
}