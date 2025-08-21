//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <pthread.h>

#define SOCKET_PATH "/tmp/unix_socket"
#define BUF_SIZE 256

void *client_handler(void *arg) {
    int client_socket = *((int *)arg);
    char buffer[BUF_SIZE];
    int num_bytes;

    // Receive message from the client
    num_bytes = recv(client_socket, buffer, BUF_SIZE, 0);
    if (num_bytes <= 0) {
        perror("recv");
        close(client_socket);
        return NULL;
    }

    buffer[num_bytes] = '\0';
    printf("Received message: %s\n", buffer);

    // Modify the message
    snprintf(buffer, sizeof(buffer), "Echo: %s", buffer);

    // Send the response back to the client
    send(client_socket, buffer, strlen(buffer), 0);
    close(client_socket);
    return NULL;
}

int main() {
    struct sockaddr_un server_addr, client_addr;
    int server_socket, client_socket, addr_len;
    pthread_t tid;

    // Create a socket
    if ((server_socket = socket(AF_UNIX, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sun_family = AF_UNIX;
    strncpy(server_addr.sun_path, SOCKET_PATH, sizeof(server_addr.sun_path) - 1);

    // Bind the socket to the address
    unlink(SOCKET_PATH);
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_socket, 5) < 0) {
        perror("listen");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    printf("Server is listening on socket: %s\n", SOCKET_PATH);

    // Loop for accepting clients
    while (1) {
        addr_len = sizeof(client_addr);
        // Accept a new client connection
        if ((client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &addr_len)) < 0) {
            perror("accept");
            continue;
        }

        printf("Accepted a new client connection.\n");

        // Create a new thread to handle the client
        pthread_create(&tid, NULL, client_handler, (void*)&client_socket);
        pthread_detach(tid); // Detach the thread so it cleans up after itself
    }

    // Cleanup and close the server socket (unreachable in this example)
    close(server_socket);
    unlink(SOCKET_PATH);
    return 0;
}