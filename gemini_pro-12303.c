//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <pthread.h>

#define BUFFER_SIZE 1024

typedef struct client_info {
    int socket_fd;
    char username[BUFFER_SIZE];
} client_info_t;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
client_info_t clients[BUFFER_SIZE];
int num_clients = 0;

void *handle_client(void *arg) {
    client_info_t *client = (client_info_t *)arg;
    char buffer[BUFFER_SIZE];
    int n;

    while ((n = read(client->socket_fd, buffer, BUFFER_SIZE)) > 0) {
        pthread_mutex_lock(&mutex);
        if (strcmp(buffer, "/quit") == 0) {
            printf("Client %s left the chat.\n", client->username);
            close(client->socket_fd);
            remove_client(client);
            pthread_mutex_unlock(&mutex);
            return NULL;
        }
        printf("Client %s: %s", client->username, buffer);
        for (int i = 0; i < num_clients; i++) {
            if (clients[i].socket_fd != client->socket_fd) {
                write(clients[i].socket_fd, buffer, n);
            }
        }
        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

void add_client(client_info_t *client) {
    pthread_mutex_lock(&mutex);
    clients[num_clients++] = *client;
    pthread_mutex_unlock(&mutex);
}

void remove_client(client_info_t *client) {
    pthread_mutex_lock(&mutex);
    for (int i = 0; i < num_clients; i++) {
        if (clients[i].socket_fd == client->socket_fd) {
            clients[i] = clients[num_clients - 1];
            num_clients--;
            break;
        }
    }
    pthread_mutex_unlock(&mutex);
}

int main() {
    int server_socket_fd, client_socket_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len;
    char buffer[BUFFER_SIZE];
    pthread_t client_thread;

    server_socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket_fd < 0) {
        perror("socket");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(6000);

    if (bind(server_socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    if (listen(server_socket_fd, 10) < 0) {
        perror("listen");
        exit(1);
    }

    while (1) {
        client_socket_fd = accept(server_socket_fd, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket_fd < 0) {
            perror("accept");
            continue;
        }

        client_info_t client;
        client.socket_fd = client_socket_fd;

        if (read(client_socket_fd, client.username, BUFFER_SIZE) < 0) {
            perror("read");
            close(client_socket_fd);
            continue;
        }

        printf("Client %s joined the chat.\n", client.username);
        add_client(&client);

        pthread_create(&client_thread, NULL, handle_client, &client);
    }

    close(server_socket_fd);
    return 0;
}