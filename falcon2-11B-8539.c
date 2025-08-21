//Falcon2-11B DATASET v1.0 Category: Network Ping Test ; Style: Romeo and Juliet
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <target_ip>\n", argv[0]);
        return 1;
    }

    int sockfd;
    struct sockaddr_in serv_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        return 1;
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(80);
    if (inet_pton(AF_INET, argv[1], &serv_addr.sin_addr) <= 0) {
        perror("ERROR: Address not supported");
        return 1;
    }

    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR: Connect failed");
        return 1;
    }

    if (send(sockfd, "GET / HTTP/1.1\r\nHost: example.com\r\n\r\n", 59, 0) < 0) {
        perror("ERROR sending request");
        return 1;
    }

    char buffer[1024];
    if (recv(sockfd, buffer, 1024, 0) < 0) {
        perror("ERROR receiving response");
        return 1;
    }

    printf("%s", buffer);

    close(sockfd);

    return 0;
}