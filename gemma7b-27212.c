//Gemma-7B DATASET v1.0 Category: Socket programming ; Style: ephemeral
#include <sys/socket.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

int main() {
    int sockfd, newsockfd;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, htons(8080));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    printf("Server listening on port 8080...\n");

    newsockfd = accept(sockfd, NULL, NULL);
    if (newsockfd < 0) {
        perror("Error accepting connection");
        exit(1);
    }

    printf("Client connected: %d\n", newsockfd);

    while (1) {
        int bytes_read = read(newsockfd, buffer, 1024);
        if (bytes_read < 0) {
            perror("Error reading");
            exit(1);
        }

        printf("Client: %s\n", buffer);

        int bytes_written = write(newsockfd, buffer, bytes_read);
        if (bytes_written < 0) {
            perror("Error writing");
            exit(1);
        }

        if (strcmp(buffer, "quit") == 0) {
            break;
        }
    }

    close(newsockfd);
    close(sockfd);

    return 0;
}