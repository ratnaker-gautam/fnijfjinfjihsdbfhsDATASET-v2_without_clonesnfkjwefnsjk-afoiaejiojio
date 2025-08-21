//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/wait.h>

#define SERVER_PORT 12345
#define BUFFER_SIZE 100

void handle_client(int sockfd, char *client_address, int client_port) {
    char buffer[BUFFER_SIZE];
    char msg[BUFFER_SIZE];

    bzero(buffer, BUFFER_SIZE);
    bzero(msg, BUFFER_SIZE);

    while (1) {
        int nread = recv(sockfd, buffer, BUFFER_SIZE, 0);
        if (nread == 0) {
            printf("Client %s:%d disconnected\n", client_address, client_port);
            break;
        }

        if (nread < 0) {
            printf("Error receiving from client %s:%d\n", client_address, client_port);
            break;
        }

        strcpy(msg, buffer);
        printf("Received from client %s:%d: %s\n", client_address, client_port, buffer);
        send(sockfd, msg, strlen(msg), 0);
    }
}

int main() {
    int listenfd, connfd, client_port;
    int yes = 1;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd < 0) {
        perror("Error opening socket");
        exit(1);
    }

    bzero((char *) &server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(SERVER_PORT);

    if (bind(listenfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("Error on binding");
        exit(1);
    }

    if (listen(listenfd, 5) < 0) {
        perror("Error on listening");
        exit(1);
    }

    while (1) {
        bzero((char *) &server_addr, sizeof(server_addr));
        server_addr.sin_family = AF_INET;
        server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
        server_addr.sin_port = htons(SERVER_PORT);

        connfd = accept(listenfd, (struct sockaddr *) &server_addr, (socklen_t *) &client_port);
        if (connfd < 0) {
            perror("Error on accept");
            exit(1);
        }

        printf("Connected by client %s:%d\n", inet_ntoa(server_addr.sin_addr), ntohs(server_addr.sin_port));

        int child;
        if ((child = fork()) == 0) {
            handle_client(connfd, inet_ntoa(server_addr.sin_addr), ntohs(server_addr.sin_port));
            close(connfd);
            exit(0);
        } else {
            close(connfd);
            wait(&child);
        }
    }

    close(listenfd);
    return 0;
}