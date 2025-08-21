//Falcon-180B DATASET v1.0 Category: Chat server ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

struct client_info {
    int sockfd;
    char username[20];
};

void *handle_client(void *arg) {
    struct client_info *client = (struct client_info *) arg;
    char buffer[BUFFER_SIZE];
    int bytes_received;

    while ((bytes_received = recv(client->sockfd, buffer, BUFFER_SIZE, 0)) > 0) {
        buffer[bytes_received] = '\0';
        printf("Client %s sent: %s\n", client->username, buffer);
    }

    close(client->sockfd);
    free(client);
}

int main() {
    int server_sockfd, new_sockfd, addrlen, bytes_received;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    pthread_t thread_id;
    struct client_info clients[MAX_CLIENTS];

    if ((server_sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    if ((bytes_received = recv(server_sockfd, buffer, BUFFER_SIZE, 0)) <= 0) {
        perror("recv failed");
        exit(EXIT_FAILURE);
    }

    printf("Server started\n");
    for (int i = 0; i < MAX_CLIENTS; i++) {
        clients[i].sockfd = -1;
    }

    while (1) {
        if ((new_sockfd = accept(server_sockfd, (struct sockaddr *) &client_addr, (socklen_t*) &addrlen)) == -1) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        printf("New client connected with IP: %s and port: %d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].sockfd == -1) {
                strcpy(clients[i].username, "Client");
                clients[i].sockfd = new_sockfd;
                pthread_create(&thread_id, NULL, handle_client, &clients[i]);
                break;
            }
        }
    }

    return 0;
}