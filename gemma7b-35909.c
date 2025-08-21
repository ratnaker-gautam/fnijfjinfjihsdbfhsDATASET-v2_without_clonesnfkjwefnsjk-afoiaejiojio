//Gemma-7B DATASET v1.0 Category: Networking ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, client_addr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, htons(8080));

    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080);
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);

    if (newsockfd < 0) {
        perror("Error accepting connection");
        exit(1);
    }

    printf("Client connected: %s:%d\n", client_addr.sin_addr.s_addr, client_addr.sin_port);

    while (1) {
        int bytes_read = read(newsockfd, buffer, 1024);

        if (bytes_read < 0) {
            perror("Error reading from socket");
            exit(1);
        }

        printf("Client: %s\n", buffer);

        if (strcmp(buffer, "quit") == 0) {
            break;
        }

        write(newsockfd, buffer, bytes_read);
    }

    close(newsockfd);
    close(sockfd);

    return 0;
}