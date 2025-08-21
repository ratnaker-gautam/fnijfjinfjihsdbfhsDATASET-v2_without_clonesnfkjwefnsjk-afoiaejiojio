//Gemma-7B DATASET v1.0 Category: Networking ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, htons(8080));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0) {
        perror("Error accepting connection");
        exit(1);
    }

    printf("Client connected: %s:%d\n", inet_ntop(&client_addr.sin_addr), client_addr.sin_port);

    while (1) {
        memset(buffer, 0, 1024);
        int bytes_read = read(newsockfd, buffer, 1024);
        if (bytes_read < 0) {
            perror("Error reading from socket");
            break;
        }

        printf("Client: %s\n", buffer);

        memset(buffer, 0, 1024);
        int bytes_written = write(newsockfd, buffer, bytes_read);
        if (bytes_written < 0) {
            perror("Error writing to socket");
            break;
        }

        printf("Server: %s\n", buffer);
    }

    close(newsockfd);
    close(sockfd);

    return 0;
}