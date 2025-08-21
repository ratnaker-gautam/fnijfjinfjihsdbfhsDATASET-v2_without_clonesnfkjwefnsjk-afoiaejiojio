//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 1234
#define MAX_CLIENTS 5

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void* create_client(int *sockfd) {
    struct sockaddr_in client;
    socklen_t client_len = sizeof(client);

    int new_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (new_socket < 0) {
        perror("Socket creation error");
        exit(1);
    }

    struct sockaddr_in server = {
       .sin_family = AF_INET,
       .sin_port = htons(PORT),
       .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(new_socket, (struct sockaddr *) &server, sizeof(server)) < 0) {
        perror("Binding error");
        exit(1);
    }

    if (listen(new_socket, MAX_CLIENTS) < 0) {
        perror("Listen error");
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *) &client, client_len) < 0) {
        perror("Connection error");
        exit(1);
    }

    return new_socket;
}

int main() {
    int sockfd, new_socket;
    struct sockaddr_in client;
    socklen_t client_len = sizeof(client);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation error");
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *) &client, client_len) < 0) {
        perror("Connection error");
        exit(1);
    }

    new_socket = create_client(&sockfd);

    if (new_socket < 0) {
        perror("Socket creation error");
        exit(1);
    }

    int n = 0;
    while (n < MAX_CLIENTS) {
        if ((new_socket = accept(sockfd, (struct sockaddr *) &client, &client_len)) < 0) {
            error("Accept error");
        }
        printf("New client connected: %s\n", inet_ntoa(client.sin_addr));
        n++;
    }

    close(new_socket);

    return 0;
}