//Falcon2-11B DATASET v1.0 Category: Port Scanner ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

void portScanner(int port) {
    int sockfd, valread, valwrite;
    struct sockaddr_in serv_addr, cli_addr;
    unsigned int serv_len = sizeof(serv_addr);
    unsigned int cli_len = sizeof(cli_addr);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("ERROR opening socket\n");
        exit(1);
    }

    bzero((char *) &serv_addr, serv_len);
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *) &serv_addr, serv_len) < 0) {
        printf("ERROR connecting\n");
        exit(1);
    }

    valread = 1;
    valwrite = 1;
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &valread, sizeof(int));
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEPORT, &valwrite, sizeof(int));

    struct sockaddr_in sin_addr;
    sin_addr.sin_family = AF_INET;
    sin_addr.sin_port = port;
    sin_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (bind(sockfd, (struct sockaddr *) &sin_addr, sizeof(sin_addr)) < 0) {
        printf("ERROR binding\n");
        exit(1);
    }

    if (listen(sockfd, 3) < 0) {
        printf("ERROR listening\n");
        exit(1);
    }

    while (1) {
        cli_len = sizeof(cli_addr);
        sockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &cli_len);
        if (sockfd < 0) {
            printf("ERROR accepting\n");
            exit(1);
        }

        char buffer[1024];
        bzero(buffer, 1024);
        read(sockfd, buffer, 1024);
        if (strcmp(buffer, "SYN-ACK") == 0) {
            printf("Port %d is open\n", port);
            close(sockfd);
            break;
        }
    }

    close(sockfd);
}

int main() {
    int i;
    for (i = 1; i <= 65535; i++) {
        portScanner(i);
    }

    return 0;
}