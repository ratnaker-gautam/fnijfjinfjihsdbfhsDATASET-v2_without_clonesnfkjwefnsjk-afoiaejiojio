//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 10

struct client_info {
    int sockfd;
    char username[256];
};

struct client_list {
    struct client_info clients[MAX_CLIENTS];
    int num_clients;
};

struct client_list clients;

pthread_mutex_t clients_lock = PTHREAD_MUTEX_INITIALIZER;

void send_message(int sockfd, char *message) {
    int len = strlen(message) + 1;
    send(sockfd, &len, sizeof(int), 0);
    send(sockfd, message, len, 0);
}

void handle_client(int sockfd) {
    char username[256];
    recv(sockfd, &username, sizeof(username), 0);

    pthread_mutex_lock(&clients_lock);
    clients.clients[clients.num_clients].sockfd = sockfd;
    strcpy(clients.clients[clients.num_clients].username, username);
    clients.num_clients++;
    pthread_mutex_unlock(&clients_lock);

    char message[256];
    while (recv(sockfd, &message, sizeof(message), 0) > 0) {
        pthread_mutex_lock(&clients_lock);
        for (int i = 0; i < clients.num_clients; i++) {
            if (clients.clients[i].sockfd != sockfd) {
                send_message(clients.clients[i].sockfd, message);
            }
        }
        pthread_mutex_unlock(&clients_lock);
    }

    pthread_mutex_lock(&clients_lock);
    for (int i = 0; i < clients.num_clients; i++) {
        if (clients.clients[i].sockfd == sockfd) {
            clients.num_clients--;
            for (int j = i; j < clients.num_clients; j++) {
                clients.clients[j] = clients.clients[j + 1];
            }
            break;
        }
    }
    pthread_mutex_unlock(&clients_lock);

    close(sockfd);
}

int main() {
    int server_sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sockfd == -1) {
        perror("socket() failed");
        return EXIT_FAILURE;
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if (bind(server_sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind() failed");
        return EXIT_FAILURE;
    }

    if (listen(server_sockfd, MAX_CLIENTS) == -1) {
        perror("listen() failed");
        return EXIT_FAILURE;
    }

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);

        int client_sockfd = accept(server_sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_sockfd == -1) {
            perror("accept() failed");
            continue;
        }

        pthread_t client_thread;
        pthread_create(&client_thread, NULL, (void *)handle_client, (void *)client_sockfd);
    }

    close(server_sockfd);

    return EXIT_SUCCESS;
}