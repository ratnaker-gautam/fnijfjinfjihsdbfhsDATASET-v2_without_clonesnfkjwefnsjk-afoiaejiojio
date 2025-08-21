//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: energetic
/* UNIX domain socket example */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>

#define TRUE 1
#define FALSE 0
#define BACKLOG 10
#define MAX_LINE_LEN 1024

int main() {
    int server_socket, client_socket;
    struct sockaddr_un server_addr, client_addr;
    socklen_t addr_size;
    char buffer[MAX_LINE_LEN];

    /* Create UNIX domain socket */
    server_socket = socket(AF_UNIX, SOCK_STREAM, 0);
    if (server_socket < 0) {
        printf("Failed to create socket\n");
        exit(1);
    }

    /* Set server address */
    server_addr.sun_family = AF_UNIX;
    strcpy(server_addr.sun_path, "/tmp/server_socket");

    /* Bind server address */
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Failed to bind socket\n");
        exit(1);
    }

    /* Listen on server socket */
    if (listen(server_socket, BACKLOG) < 0) {
        printf("Failed to listen on socket\n");
        exit(1);
    }

    printf("Server is listening on socket %s\n", server_addr.sun_path);

    /* Accept client connection */
    addr_size = sizeof(client_addr);
    client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_size);
    if (client_socket < 0) {
        printf("Failed to accept client connection\n");
        exit(1);
    }

    /* Send welcome message to client */
    snprintf(buffer, MAX_LINE_LEN, "Welcome to the server, client %s\n", client_addr.sun_path);
    send(client_socket, buffer, strlen(buffer), 0);

    /* Receive message from client */
    memset(buffer, 0, MAX_LINE_LEN);
    recv(client_socket, buffer, MAX_LINE_LEN, 0);
    printf("Client message: %s\n", buffer);

    /* Close sockets */
    close(client_socket);
    close(server_socket);

    return 0;
}