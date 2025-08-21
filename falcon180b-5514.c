//Falcon-180B DATASET v1.0 Category: Networking ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void error_handling(char *message);

int main() {
    int sockfd, newsockfd, clilen;
    struct sockaddr_in server, client;
    char buffer[BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        error_handling("socket failed");
    }

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        error_handling("bind failed");
    }

    if (listen(sockfd, 5) < 0) {
        error_handling("listen");
    }

    while (1) {
        clilen = sizeof(client);
        newsockfd = accept(sockfd, (struct sockaddr *)&client, (socklen_t*)&clilen);
        if (newsockfd < 0) {
            error_handling("accept");
        }

        printf("New connection from %s:%d\n", inet_ntoa(client.sin_addr), ntohs(client.sin_port));

        send(newsockfd, "Welcome to the future!\n", strlen("Welcome to the future!\n"), 0);

        while (1) {
            bzero(buffer, BUFFER_SIZE);
            int bytes_received = recv(newsockfd, buffer, BUFFER_SIZE, 0);
            if (bytes_received <= 0) {
                close(newsockfd);
                break;
            }

            printf("Received: %s\n", buffer);

            send(newsockfd, buffer, strlen(buffer), 0);
        }

        close(newsockfd);
    }

    close(sockfd);

    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(1);
}