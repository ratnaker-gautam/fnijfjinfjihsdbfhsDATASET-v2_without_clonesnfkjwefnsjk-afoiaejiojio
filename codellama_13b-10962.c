//Code Llama-13B DATASET v1.0 Category: Chat server ; Style: all-encompassing
/*
 * chat_server.c
 *
 * A simple chat server example program.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, new_sockfd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[BUFFER_SIZE];
    int n, i;

    /* Create the server socket */
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket() failed");
        exit(1);
    }

    /* Initialize the server address */
    bzero((char *) &server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(5000);

    /* Bind the server socket to the given address and port */
    if (bind(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("bind() failed");
        exit(1);
    }

    /* Listen for incoming connections */
    if (listen(sockfd, MAX_CLIENTS) < 0) {
        perror("listen() failed");
        exit(1);
    }

    printf("Chat server listening on port %d...\n", ntohs(server_addr.sin_port));

    /* Accept incoming connections */
    for (i = 0; i < MAX_CLIENTS; i++) {
        new_sockfd = accept(sockfd, (struct sockaddr *) &client_addr, &client_len);
        if (new_sockfd < 0) {
            perror("accept() failed");
            exit(1);
        }

        printf("New client connected from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        /* Receive messages from client */
        while (1) {
            n = recv(new_sockfd, buffer, BUFFER_SIZE, 0);
            if (n < 0) {
                perror("recv() failed");
                exit(1);
            }

            if (n == 0) {
                printf("Client disconnected\n");
                break;
            }

            /* Echo the message back to the client */
            send(new_sockfd, buffer, n, 0);
        }

        close(new_sockfd);
    }

    close(sockfd);

    return 0;
}