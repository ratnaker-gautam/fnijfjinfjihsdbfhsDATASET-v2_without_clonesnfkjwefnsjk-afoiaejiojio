//Falcon2-11B DATASET v1.0 Category: Internet Speed Test Application ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[1024];
    char *host = "www.google.com";
    int connectionEstablished = 0;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(EXIT_FAILURE);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(80);
    if (inet_pton(AF_INET, host, &serv_addr.sin_addr) <= 0) {
        perror("ERROR, could not resolve host");
        exit(EXIT_FAILURE);
    }

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR connecting");
        exit(EXIT_FAILURE);
    }

    connectionEstablished = 1;

    while (!connectionEstablished) {
        printf("Testing connection...\n");
        n = write(sockfd, "GET / HTTP/1.1\r\nHost: www.google.com\r\n\r\n", 50);
        if (n < 0) {
            perror("ERROR writing to socket");
            exit(EXIT_FAILURE);
        }

        memset(buffer, 0, sizeof(buffer));
        n = read(sockfd, buffer, sizeof(buffer));
        if (n < 0) {
            perror("ERROR reading from socket");
            exit(EXIT_FAILURE);
        }

        printf("Response: %s\n", buffer);

        connectionEstablished = 1;
    }

    printf("Connection established!\n");

    return 0;
}