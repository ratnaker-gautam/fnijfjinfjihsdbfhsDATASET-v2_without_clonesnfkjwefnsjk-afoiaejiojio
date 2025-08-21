//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 10

typedef struct client_info {
    int socket;
    struct sockaddr_in address;
} client_info;

client_info clients[MAX_CLIENTS];
int num_clients = 0;

pthread_mutex_t mutex;

void *handle_client(void *arg) {
    client_info *client = (client_info *)arg;

    char buffer[256];
    int n;

    while ((n = read(client->socket, buffer, sizeof(buffer))) > 0) {
        pthread_mutex_lock(&mutex);
        printf("Received from client %d: %s", client->socket, buffer);
        pthread_mutex_unlock(&mutex);

        write(client->socket, buffer, n);
    }

    pthread_mutex_lock(&mutex);
    printf("Client %d disconnected\n", client->socket);
    pthread_mutex_unlock(&mutex);

    close(client->socket);
    pthread_exit(NULL);
}

int main() {
    int server_socket, new_socket;
    struct sockaddr_in server_address, client_address;
    socklen_t client_address_len;
    int i;

    pthread_t threads[MAX_CLIENTS];

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    if (listen(server_socket, 5) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    pthread_mutex_init(&mutex, NULL);

    while (1) {
        client_address_len = sizeof(client_address);
        new_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_len);
        if (new_socket == -1) {
            perror("accept");
            continue;
        }

        pthread_mutex_lock(&mutex);
        if (num_clients >= MAX_CLIENTS) {
            pthread_mutex_unlock(&mutex);
            close(new_socket);
            continue;
        }

        clients[num_clients].socket = new_socket;
        clients[num_clients].address = client_address;
        num_clients++;
        pthread_mutex_unlock(&mutex);

        pthread_create(&threads[num_clients - 1], NULL, handle_client, &clients[num_clients - 1]);
    }

    pthread_mutex_destroy(&mutex);
    close(server_socket);

    return EXIT_SUCCESS;
}