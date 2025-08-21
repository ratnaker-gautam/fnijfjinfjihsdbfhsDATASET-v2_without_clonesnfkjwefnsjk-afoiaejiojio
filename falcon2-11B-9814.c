//Falcon2-11B DATASET v1.0 Category: Network Packet Monitoring ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 8080

int main() {
    struct sockaddr_in server;
    int sockfd, n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    bzero((char *) &server, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *) &server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sockfd, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        struct sockaddr_in client;
        socklen_t len = sizeof(client);
        int newsockfd = accept(sockfd, (struct sockaddr *) &client, &len);
        if (newsockfd < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("Connection from %s:%d\n", inet_ntoa(client.sin_addr), ntohs(client.sin_port));
        while ((n = recv(newsockfd, NULL, 0, 0)) > 0) {
            printf("Received %d bytes: ", n);
            char buf[n];
            memset(buf, 0, n);
            recv(newsockfd, buf, n, 0);
            printf("%s", buf);
        }
        close(newsockfd);
    }

    return 0;
}