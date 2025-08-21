//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 5

void *handler(void *conn) {
    int sock = *(int *) conn;
    char buffer[1024];
    while (1) {
        bzero(buffer, 1024);
        recv(sock, buffer, 1024, 0);
        printf("Received message: %s\n", buffer);
        send(sock, buffer, strlen(buffer), 0);
    }
}

int main() {
    int listen_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;

    // Create socket
    listen_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_sock == -1) {
        printf("Error creating socket\n");
        exit(EXIT_FAILURE);
    }

    // Set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket to address
    if (bind(listen_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(EXIT_FAILURE);
    }

    // Listen for connections
    if (listen(listen_sock, BACKLOG) == -1) {
        printf("Error listening on socket\n");
        exit(EXIT_FAILURE);
    }

    while (1) {
        // Accept connection
        socklen_t addr_size = sizeof(client_addr);
        client_sock = accept(listen_sock, (struct sockaddr *)&client_addr, &addr_size);
        if (client_sock == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        // Spawn thread to handle connection
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, (void *)handler, (void *)&client_sock);
    }

    close(listen_sock);
    return 0;
}