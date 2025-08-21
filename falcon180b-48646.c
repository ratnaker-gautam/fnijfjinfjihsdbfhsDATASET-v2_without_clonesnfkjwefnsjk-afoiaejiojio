//Falcon-180B DATASET v1.0 Category: Chat server ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int server_socket;
int client_sockets[MAX_CLIENTS];
int num_clients = 0;

void *handle_client(void *client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_received;

    while ((bytes_received = recv(*((int *) client_socket), buffer, BUFFER_SIZE, 0)) > 0) {
        buffer[bytes_received] = '\0';
        printf("Client %d says: %s\n", *((int *) client_socket), buffer);
        for (int i = 0; i < num_clients; i++) {
            if (i!= *((int *) client_socket)) {
                send(*((int *) &client_sockets[i]), buffer, strlen(buffer), 0);
            }
        }
    }

    close(*((int *) client_socket));
    num_clients--;
}

int main() {
    int opt = 1;
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    for (int i = 0; i < MAX_CLIENTS; i++) {
        client_sockets[i] = 0;
    }

    struct sockaddr_in server_addr, client_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    bind(server_socket, (struct sockaddr *) &server_addr, sizeof(server_addr));
    listen(server_socket, 3);

    printf("Chat server started on port 8080\n");

    while (1) {
        socklen_t addr_size = sizeof(client_addr);
        int new_client = accept(server_socket, (struct sockaddr *) &client_addr, &addr_size);

        if (num_clients >= MAX_CLIENTS) {
            send(new_client, "Server is full. Please try again later.\n", 37, 0);
            close(new_client);
        } else {
            client_sockets[num_clients] = new_client;
            num_clients++;
            pthread_t thread_id;
            pthread_create(&thread_id, NULL, handle_client, (void *) &client_sockets[num_clients - 1]);
        }
    }

    return 0;
}