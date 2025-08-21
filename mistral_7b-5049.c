//MISTRAL-7B DATASET v1.0 Category: Chat server ; Style: calm
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#define PORT 8080
#define MAX_LINE 1024
#define BUFFER_SIZE 1024

void error_handling(const char *message) {
    perror(message);
    exit(1);
}

int main(int argc, char *argv[]) {
    int sockfd, new_sockfd;
    struct sockaddr_in serv_addr, cli_addr;
    int clilen;
    char buffer[BUFFER_SIZE];
    char message[MAX_LINE];
    memset(&serv_addr, 0, sizeof(serv_addr));
    memset(&cli_addr, 0, sizeof(cli_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(PORT);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) error_handling("ERROR opening socket");

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        error_handling("ERROR on binding");

    listen(sockfd, 5);
    clilen = sizeof(cli_addr);

    while (true) {
        new_sockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (new_sockfd < 0) error_handling("ERROR on accept");

        printf("New connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr),
               ntohs(cli_addr.sin_port));

        bzero(buffer, BUFFER_SIZE);
        bzero(message, MAX_LINE);

        while (true) {
            int n = recv(new_sockfd, buffer, BUFFER_SIZE, 0);
            if (n < 0) error_handling("ERROR while receiving the data");
            if (n == 0) break;

            for (int i = 0; i < n; i++) {
                if (buffer[i] == '/' && buffer[i + 1] == 'q') {
                    strcat(message, "You said quit.\n");
                    send(new_sockfd, message, strlen(message), 0);
                    close(new_sockfd);
                    break;
                }

                message[strlen(message)] = buffer[i];
            }
        }

        printf("Message from client: %s\n", message);
    }

    close(sockfd);
    return 0;
}