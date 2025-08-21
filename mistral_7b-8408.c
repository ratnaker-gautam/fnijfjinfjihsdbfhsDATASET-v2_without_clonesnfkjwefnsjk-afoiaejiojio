//MISTRAL-7B DATASET v1.0 Category: Chat server ; Style: retro
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>

#define PORT 8080
#define MAXLINE 1024

int main() {
    int sockfd, new_sockfd, client_sockfd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(struct sockaddr_in);
    char buffer[MAXLINE];
    int n;

    // Initialize socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation error");
        exit(EXIT_FAILURE);
    }

    // Set up the address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the address and port
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind error");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("listen error");
        exit(EXIT_FAILURE);
    }

    printf("Chat server started on port %d\n", PORT);

    while (1) {
        // Accept a new connection
        if ((new_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len)) < 0) {
            perror("accept error");
            continue;
        }

        // Fork a new process for the new connection
        if ((client_sockfd = fork()) < 0) {
            perror("fork error");
            close(new_sockfd);
            continue;
        }

        // In the child process, handle the connection
        if (client_sockfd > 0) {
            memset(buffer, 0, MAXLINE);
            while ((n = recv(new_sockfd, buffer, MAXLINE, 0)) > 0) {
                printf("Received message: %s\n", buffer);
                fputs(buffer, stdout); // Echo the message back to the client
                memset(buffer, 0, MAXLINE);
            }

            close(new_sockfd);
            exit(EXIT_SUCCESS);
        }

        // In the parent process, wait for the child to finish
        wait(NULL);
    }

    close(sockfd);
    return EXIT_SUCCESS;
}