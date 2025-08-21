//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 8080
#define BUFSIZE 1024

void *handle_client(void *data) {
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;
    int sockfd, newsockfd, len, n;
    char buffer[BUFSIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket failed");
        return NULL;
    }

    bzero((char *)&server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        return NULL;
    }

    if (listen(sockfd, 5) < 0) {
        perror("listen");
        return NULL;
    }

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, (socklen_t *)&len);
        if (newsockfd < 0) {
            perror("accept");
            return NULL;
        }

        printf("New connection: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while ((n = recv(newsockfd, buffer, BUFSIZE, 0)) > 0) {
            printf("Received: %s\n", buffer);
            if (send(newsockfd, buffer, n, 0) < 0) {
                perror("send");
                return NULL;
            }
        }

        if (n < 0) {
            perror("recv");
            return NULL;
        }

        printf("Connection closed\n");
        close(newsockfd);
    }

    close(sockfd);
    return NULL;
}

int main() {
    pthread_t thread;

    if (pthread_create(&thread, NULL, handle_client, NULL)) {
        perror("pthread_create failed");
        return 1;
    }

    printf("Server is running on port %d\n", PORT);
    return 0;
}