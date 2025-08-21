//MISTRAL-7B DATASET v1.0 Category: Networking ; Style: single-threaded
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void error_handling(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[]) {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) error_handling("socket()");

    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        error_handling("bind()");

    if (listen(sockfd, 5) < 0) error_handling("listen()");

    printf("Listening on port %d...\n", PORT);

    while (true) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int new_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
        if (new_sockfd < 0) error_handling("accept()");
        printf("Connected client: %s:%d\n",
               inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        char buffer[BUFFER_SIZE];
        int message_len;
        while ((message_len = recv(new_sockfd, buffer, BUFFER_SIZE, 0)) > 0) {
            printf("Received message: %s", buffer);
            // Process the received message here

            char response[BUFFER_SIZE];
            strcpy(response, "Hello, client!");
            send(new_sockfd, response, strlen(response), 0);
        }

        if (message_len == 0) {
            printf("Client disconnected\n");
            close(new_sockfd);
        } else if (message_len < 0) {
            error_handling("recv()");
        }
    }

    close(sockfd);
    return 0;
}