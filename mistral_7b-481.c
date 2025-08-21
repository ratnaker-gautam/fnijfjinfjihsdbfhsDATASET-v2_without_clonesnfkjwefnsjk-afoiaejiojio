//MISTRAL-7B DATASET v1.0 Category: Networking ; Style: light-weight
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void error_handling(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[]) {
    int sockfd, new_sockfd;
    struct sockaddr_in serv_addr, cli_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) error_handling("Failed to open socket\n");

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1)
        error_handling("Failed to bind\n");

    listen(sockfd, 5);

    printf("Listening on port %d...\n", PORT);

    while (1) {
        socklen_t clilen = sizeof(cli_addr);
        new_sockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (new_sockfd == -1) error_handling("Failed to accept\n");

        printf("Connected client: %s:%d\n",
               inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        char buffer[BUFFER_SIZE];
        int str_len;

        while ((str_len = recv(new_sockfd, buffer, BUFFER_SIZE, 0)) > 0) {
            printf("Received message: %s", buffer);

            for (int i = 0; i < str_len; i++) {
                if (buffer[i] >= 'A' && buffer[i] <= 'Z') {
                    buffer[i] += 32;
                } else if (buffer[i] >= 'a' && buffer[i] <= 'z') {
                    buffer[i] -= 32;
                }
            }

            send(new_sockfd, buffer, str_len, 0);
        }

        close(new_sockfd);
    }

    close(sockfd);
    return 0;
}