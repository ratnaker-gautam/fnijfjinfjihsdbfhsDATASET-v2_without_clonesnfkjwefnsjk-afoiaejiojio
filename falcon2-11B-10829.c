//Falcon2-11B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <string.h>
#include <pthread.h>
#include <errno.h>

typedef struct {
    int sockfd;
    char buffer[1024];
} client_t;

int create_socket() {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    return sockfd;
}

int bind_socket(int sockfd, const char* server_addr, int server_port) {
    struct sockaddr_in server_addr_in;
    server_addr_in.sin_family = AF_INET;
    server_addr_in.sin_port = htons(server_port);
    server_addr_in.sin_addr.s_addr = inet_addr(server_addr);

    if (bind(sockfd, (struct sockaddr*)&server_addr_in, sizeof(server_addr_in)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }
    return sockfd;
}

int listen_socket(int sockfd, int backlog) {
    if (listen(sockfd, backlog) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }
    return sockfd;
}

void* accept_client(void* arg) {
    client_t* client = (client_t*)arg;
    int client_sockfd = accept(client->sockfd, NULL, NULL);
    if (client_sockfd < 0) {
        perror("Accept failed");
        exit(EXIT_FAILURE);
    }
    printf("New client connected.\n");
    while (1) {
        int n = read(client_sockfd, client->buffer, sizeof(client->buffer));
        if (n < 0) {
            perror("Read failed");
            exit(EXIT_FAILURE);
        }
        printf("Received: %s\n", client->buffer);
        send(client_sockfd, client->buffer, n, 0);
    }
    close(client_sockfd);
    pthread_exit(NULL);
}

int main(int argc, char** argv) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <server-address>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char* server_addr = argv[1];
    int server_port = 12345;

    int sockfd = create_socket();
    sockfd = bind_socket(sockfd, server_addr, server_port);
    sockfd = listen_socket(sockfd, 5);

    pthread_t thread;
    client_t client;
    client.sockfd = sockfd;
    pthread_create(&thread, NULL, accept_client, (void*)&client);

    pthread_join(thread, NULL);

    close(sockfd);

    return 0;
}