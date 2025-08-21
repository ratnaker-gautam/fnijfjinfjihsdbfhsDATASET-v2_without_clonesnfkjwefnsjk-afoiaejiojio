//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BACKLOG 10
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int socket_fd, new_socket_fd;
struct sockaddr_in server_addr, client_addr;
int opt = 1;
int addrlen = sizeof(client_addr);
int client_socket_fds[MAX_CLIENTS];
int num_clients = 0;

void *handle_client(void *arg) {
    int client_socket_fd = *(int *) arg;

    char buffer[BUFFER_SIZE];
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(client_socket_fd, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) {
            break;
        }

        printf("Client %d sent message: %s\n", client_socket_fd, buffer);

        // Send message to all connected clients
        for (int i = 0; i < num_clients; i++) {
            if (i!= client_socket_fd) {
                send(client_socket_fds[i], buffer, strlen(buffer), 0);
            }
        }
    }

    close(client_socket_fd);
    return NULL;
}

int main() {
    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    setsockopt(socket_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(socket_fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(socket_fd, BACKLOG) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Server started on port %d\n", PORT);

    while (1) {
        socklen_t client_size = sizeof(client_addr);
        new_socket_fd = accept(socket_fd, (struct sockaddr *) &client_addr, &client_size);
        if (new_socket_fd == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        if (num_clients >= MAX_CLIENTS) {
            close(new_socket_fd);
            printf("Maximum number of clients reached\n");
            continue;
        }

        client_socket_fds[num_clients] = new_socket_fd;
        num_clients++;

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handle_client, (void *) &new_socket_fd);
    }

    close(socket_fd);
    return 0;
}