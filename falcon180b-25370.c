//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <errno.h>
#include <pthread.h>
#include <time.h>

#define BUFFER_SIZE 1024
#define PORT 587
#define MAX_CLIENTS 10
#define DELAY 1

struct client_data {
    int socket;
    char *username;
    char *password;
    char *from;
    char *to;
    char *subject;
    char *message;
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;
    int message_length;
    int is_connected;
};

void *handle_client(void *arg) {
    struct client_data *client_data = (struct client_data *) arg;

    char buffer[BUFFER_SIZE];
    int bytes_received;

    while (1) {
        bytes_received = recv(client_data->socket, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) {
            break;
        }

        printf("Received message: %s\n", buffer);

        send(client_data->socket, "Message received.\n", strlen("Message received.\n"), 0);
    }

    close(client_data->socket);
    free(client_data);
}

void *accept_connections(void *arg) {
    int server_socket = *(int *) arg;

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t addr_len = sizeof(client_addr);
        int client_socket = accept(server_socket, (struct sockaddr *) &client_addr, &addr_len);

        if (client_socket == -1) {
            perror("accept");
            continue;
        }

        printf("Client connected: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handle_client, (void *) &client_addr);
    }
}

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        exit(1);
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(server_socket, MAX_CLIENTS) == -1) {
        perror("listen");
        exit(1);
    }

    printf("SMTP server started on port %d\n", PORT);

    pthread_t thread_id;
    pthread_create(&thread_id, NULL, accept_connections, (void *) &server_socket);

    while (1) {
        sleep(DELAY);
    }

    return 0;
}