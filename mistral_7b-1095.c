//MISTRAL-7B DATASET v1.0 Category: TCP/IP Programming ; Style: intelligent
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <errno.h>

#define PORT 8080
#define MAXLINE 1024
#define BUFFER_SIZE 256

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, client_sockfd, clilen;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    ssize_t recv_len;
    int i;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <port>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    if (listen(sockfd, 5) < 0) {
        perror("listen");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    printf("Listening on port %d...\n", PORT);

    while (1) {
        clilen = sizeof(client_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clilen);
        if (newsockfd < 0) {
            perror("accept");
            continue;
        }

        client_sockfd = fork();

        if (client_sockfd > 0) { // parent process
            printf("Accepted connection from %s:%d\n",
                   inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

            recv(newsockfd, buffer, MAXLINE, 0);
            printf("Received message: %s\n", buffer);

            send(newsockfd, "Hello, client!", strlen("Hello, client!"), 0);

            close(newsockfd);
        } else if (client_sockfd == 0) { // child process
            memset(buffer, 0, BUFFER_SIZE);

            while (1) {
                recv_len = recv(newsockfd, buffer, BUFFER_SIZE, 0);
                if (recv_len <= 0) {
                    break;
                }

                printf("Received message from client: %s\n", buffer);

                for (i = 0; i < strlen(buffer); i++) {
                    buffer[i] = toupper((unsigned char)buffer[i]);
                }

                send(newsockfd, buffer, strlen(buffer), 0);
            }

            close(newsockfd);
            exit(EXIT_SUCCESS);
        } else { // error
            perror("fork");
            close(newsockfd);
        }
    }

    close(sockfd);
    exit(EXIT_FAILURE);
}