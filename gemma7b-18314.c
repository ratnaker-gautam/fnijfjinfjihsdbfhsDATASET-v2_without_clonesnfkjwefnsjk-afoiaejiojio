//Gemma-7B DATASET v1.0 Category: Networking ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <netdb.h>

int main() {
    int sockfd, newsockfd, clientlen, n, recvlen;
    char buffer[1024];
    struct sockaddr_in server_addr, client_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    memset(&client_addr, 0, sizeof(client_addr));

    sockfd = socket(AF_INET, SOCK_STREAM, htons(80));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    clientlen = sizeof(client_addr);

    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);
    if (newsockfd < 0) {
        perror("Error accepting connection");
        exit(1);
    }

    recvlen = recv(newsockfd, buffer, 1024, 0);
    if (recvlen < 0) {
        perror("Error receiving data");
        exit(1);
    }

    printf("Received message: %s\n", buffer);

    n = write(newsockfd, buffer, recvlen);
    if (n < 0) {
        perror("Error sending data");
        exit(1);
    }

    close(newsockfd);
    close(sockfd);

    return 0;
}