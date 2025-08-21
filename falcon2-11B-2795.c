//Falcon2-11B DATASET v1.0 Category: Networking ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <signal.h>

#define PORT 8080

void handle_sigint(int sig) {
    printf("\nExiting...\n");
    exit(0);
}

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;

    signal(SIGINT, handle_sigint);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    if (listen(sockfd, 5) < 0) {
        perror("ERROR on listen");
        exit(1);
    }

    while (1) {
        portno = accept(sockfd, (struct sockaddr*)&serv_addr, (socklen_t*)&n);
        if (portno < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        printf("Client connected.\n");
        char buffer[1024];
        bzero(buffer, 1024);

        while (1) {
            n = read(portno, buffer, 1024);
            if (n < 0) {
                perror("ERROR reading from socket");
                exit(1);
            }
            if (n == 0) {
                break;
            }
            printf("Received: %s\n", buffer);
            send(portno, "ACK", 3, 0);
            bzero(buffer, 1024);
        }

        close(portno);
    }

    close(sockfd);
    return 0;
}