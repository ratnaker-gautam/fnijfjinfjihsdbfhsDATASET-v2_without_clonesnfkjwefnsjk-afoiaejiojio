//Code Llama-13B DATASET v1.0 Category: Client Server Application ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_BUFFER 1024
#define PORT 8080

void server_main() {
    int sockfd, new_sockfd;
    socklen_t client_len;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAX_BUFFER];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation error");
        exit(EXIT_FAILURE);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind error");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 3);

    while (1) {
        client_len = sizeof(client_addr);
        new_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
        if (new_sockfd < 0) {
            perror("Accept error");
            exit(EXIT_FAILURE);
        }

        if (recv(new_sockfd, buffer, MAX_BUFFER, 0) < 0) {
            perror("Recv error");
            exit(EXIT_FAILURE);
        }

        printf("Received message: %s\n", buffer);

        if (send(new_sockfd, buffer, strlen(buffer), 0) < 0) {
            perror("Send error");
            exit(EXIT_FAILURE);
        }

        close(new_sockfd);
    }
}

void client_main() {
    int sockfd, n;
    struct sockaddr_in server_addr;
    char buffer[MAX_BUFFER];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation error");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connect error");
        exit(EXIT_FAILURE);
    }

    printf("Enter message: ");
    fgets(buffer, MAX_BUFFER, stdin);

    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("Send error");
        exit(EXIT_FAILURE);
    }

    if (recv(sockfd, buffer, MAX_BUFFER, 0) < 0) {
        perror("Recv error");
        exit(EXIT_FAILURE);
    }

    printf("Received message: %s\n", buffer);

    close(sockfd);
}

int main() {
    if (fork() == 0) {
        client_main();
    } else {
        server_main();
    }

    return 0;
}