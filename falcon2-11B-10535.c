//Falcon2-11B DATASET v1.0 Category: Networking ; Style: medieval
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(12345);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sockfd, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    for (;;) {
        sockfd = accept(sockfd, (struct sockaddr*)NULL, NULL);
        if (sockfd < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("A new connection has arrived!\n");

        char buffer[1024];
        n = read(sockfd, buffer, 1024);
        if (n < 0) {
            perror("read");
            exit(EXIT_FAILURE);
        }

        buffer[n] = '\0';
        printf("Received: %s\n", buffer);

        n = write(sockfd, buffer, strlen(buffer));
        if (n < 0) {
            perror("write");
            exit(EXIT_FAILURE);
        }

        close(sockfd);
    }

    return 0;
}