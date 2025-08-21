//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: intelligent
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[100];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("ERROR opening socket\n");
        return -1;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(5000);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("ERROR on binding\n");
        return -1;
    }

    if (listen(sockfd, 5) < 0) {
        printf("ERROR on listen\n");
        return -1;
    }

    while (1) {
        sockfd = accept(sockfd, (struct sockaddr *)NULL, NULL);
        if (sockfd < 0) {
            printf("ERROR on accept\n");
            return -1;
        }

        printf("Connected by client\n");
        n = read(sockfd, buffer, 100);
        if (n < 0) {
            printf("ERROR reading from socket\n");
            return -1;
        }

        printf("Received message: %s\n", buffer);
        send(sockfd, "Hello, Client!\n", strlen("Hello, Client!\n"), 0);

        close(sockfd);
    }

    close(sockfd);
    return 0;
}