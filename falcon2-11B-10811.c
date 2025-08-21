//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 5000
#define MAX_CLIENTS 10

int main(int argc, char *argv[]) {
    int listen_socket, conn_socket, addrlen;
    struct sockaddr_in server_addr, client_addr;
    struct hostent *server;

    // Initialize socket descriptors
    listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    // Set up server address and port
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;
    bzero(&(server_addr.sin_zero), 8);

    // Bind socket to port
    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    // Start listening for connections
    if (listen(listen_socket, MAX_CLIENTS) < 0) {
        perror("ERROR on listen");
        exit(1);
    }

    printf("Chat Server is now running on port %d\n", PORT);

    // Accept and handle client connections
    while (1) {
        addrlen = sizeof(client_addr);
        conn_socket = accept(listen_socket, (struct sockaddr *)&client_addr, &addrlen);
        if (conn_socket < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        // Accept connection and start communication
        printf("New client connected from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        char buffer[256];
        char username[50];
        int i;

        // Receive client's username
        recv(conn_socket, username, 50, 0);

        // Echo client's username back to them
        send(conn_socket, username, strlen(username), 0);

        // Receive and echo messages from client
        while (1) {
            memset(buffer, 0, 256);
            memset(username, 0, 50);
            i = recv(conn_socket, buffer, 255, 0);
            if (i <= 0) break;

            // Echo message back to client
            send(conn_socket, buffer, i, 0);
        }

        // Close connection
        close(conn_socket);
    }

    close(listen_socket);
    return 0;
}