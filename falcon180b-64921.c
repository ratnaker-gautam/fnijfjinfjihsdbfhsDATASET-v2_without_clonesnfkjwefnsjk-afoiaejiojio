//Falcon-180B DATASET v1.0 Category: Chat server ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define MAX_MESSAGE_LENGTH 1024

int server_socket;
int client_sockets[MAX_CLIENTS];
int num_clients;

void *handle_client(void *client_socket) {
    char message[MAX_MESSAGE_LENGTH];
    while (1) {
        memset(message, 0, MAX_MESSAGE_LENGTH);
        int bytes_received = recv((int)client_socket, message, MAX_MESSAGE_LENGTH, 0);
        if (bytes_received <= 0) {
            break;
        }
        printf("Client %d sent message: %s\n", *(int*)client_socket, message);
        for (int i = 0; i < num_clients; i++) {
            if (client_sockets[i]!= (int)client_socket) {
                send(client_sockets[i], message, strlen(message), 0);
            }
        }
    }
    close((int)client_socket);
    num_clients--;
}

void accept_connections() {
    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket == -1) {
            break;
        }
        printf("Client %d connected\n", num_clients);
        client_sockets[num_clients] = client_socket;
        num_clients++;
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handle_client, (void*)&client_socket);
    }
}

int main(int argc, char *argv[]) {
    int opt;
    int port = 8080;

    while ((opt = getopt(argc, argv, "p:"))!= -1) {
        switch (opt) {
            case 'p':
                port = atoi(optarg);
                break;
            default:
                fprintf(stderr, "Invalid option: -%c\n", opt);
                return 1;
        }
    }

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        fprintf(stderr, "Error creating socket\n");
        return 1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        fprintf(stderr, "Error binding socket\n");
        return 1;
    }

    if (listen(server_socket, MAX_CLIENTS) == -1) {
        fprintf(stderr, "Error listening on socket\n");
        return 1;
    }

    printf("Chat server started on port %d\n", port);
    accept_connections();

    return 0;
}