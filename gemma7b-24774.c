//Gemma-7B DATASET v1.0 Category: Chat server ; Style: Dennis Ritchie
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_CLIENTS 5

int main() {

    int sockfd, newsockfd, clientfd[MAX_CLIENTS];
    char buffer[1024];
    int i, client_num = 0;

    sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));
    if (sockfd < 0) {
        perror("Error creating socket");
        return 1;
    }

    listen(sockfd, MAX_CLIENTS);

    while (client_num < MAX_CLIENTS) {
        newsockfd = accept(sockfd, NULL, NULL);
        if (newsockfd < 0) {
            perror("Error accepting connection");
            continue;
        }

        clientfd[client_num] = newsockfd;
        client_num++;

        printf("Client %d connected\n", client_num);

        while (1) {
            int bytes_read = read(clientfd[client_num], buffer, 1024);
            if (bytes_read < 0) {
                perror("Error reading from client");
                break;
            }

            printf("Client %d: %s\n", client_num, buffer);

            int bytes_sent = write(clientfd[client_num], buffer, bytes_read);
            if (bytes_sent < 0) {
                perror("Error writing to client");
                break;
            }

            if (strcmp(buffer, "quit") == 0) {
                break;
            }
        }

        close(clientfd[client_num]);
        printf("Client %d disconnected\n", client_num);
    }

    close(sockfd);

    return 0;
}