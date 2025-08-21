//MISTRAL-7B DATASET v1.0 Category: TCP/IP Programming ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

#define PORT 8080

int main() {
    int sockfd, newsockfd, client_len;
    struct sockaddr_in server, client;
    char buffer[1024], message[100];
    pid_t child_pid;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 3);

    while (1) {
        client_len = sizeof(client);
        newsockfd = accept(sockfd, (struct sockaddr *)&client, &client_len);
        if (newsockfd < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        printf("New client connected: %s:%d\n", inet_ntoa(client.sin_addr), ntohs(client.sin_port));

        child_pid = fork();

        if (child_pid < 0) {
            perror("fork failed");
            exit(EXIT_FAILURE);
        } else if (child_pid > 0) {
            close(newsockfd);
            continue;
        }

        memset(buffer, 0, 1024);
        memset(message, 0, 100);

        read(newsockfd, buffer, 1024);
        printf("Received message from client: %s\n", buffer);

        strcpy(message, "Your message has been intercepted by the server!");
        write(newsockfd, message, strlen(message));

        close(newsockfd);

        execlp("/bin/sh", "/bin/sh", NULL);
        perror("exec failed");
        exit(EXIT_FAILURE);
    }

    close(sockfd);
    return 0;
}