//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SERV_PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int listen_socket, client_socket, new_socket;
    struct sockaddr_in server_addr, client_addr;
    int addrlen = sizeof(client_addr);
    char buffer[BUFFER_SIZE];
    int max_clients = 0;
    int client_sockets[MAX_CLIENTS];
    int i;

    // create socket
    listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // set up server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(SERV_PORT);

    // bind socket to server address
    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    // listen for incoming connections
    if (listen(listen_socket, MAX_CLIENTS) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Server is listening on port %d\n", SERV_PORT);

    while (1) {
        // accept incoming connection
        if ((new_socket = accept(listen_socket, (struct sockaddr *)&client_addr, &addrlen)) == -1) {
            printf("Error accepting connection\n");
            exit(1);
        }

        // check if max number of clients has been reached
        for (i = 0; i < max_clients; i++) {
            if (client_sockets[i] == 0) {
                client_sockets[i] = new_socket;
                printf("Client %d connected\n", i+1);
                max_clients++;
                break;
            }
        }

        // if max number of clients has been reached, close connection
        if (i == max_clients) {
            close(new_socket);
            printf("Server is full, closing connection\n");
        }
    }

    return 0;
}