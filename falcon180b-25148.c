//Falcon-180B DATASET v1.0 Category: Networking ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/time.h>

#define MAX 1000

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno, clilen, i, sd, len, valread, sd2;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];
    char *message = "Welcome to the server! ";
    struct timeval timeout;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    portno = 8080;

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);
    clilen = sizeof(cli_addr);
    puts("Waiting for connections...");

    while (1) {
        sd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (sd < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }
        puts("New connection");

        sd2 = dup(sd);
        setsockopt(sd2, SOL_SOCKET, SO_RCVTIMEO, (char *)&timeout, sizeof(timeout));
        setsockopt(sd2, SOL_SOCKET, SO_SNDTIMEO, (char *)&timeout, sizeof(timeout));

        send(sd2, message, strlen(message), 0);
        while (1) {
            memset(buffer, 0, MAX);
            valread = recv(sd2, buffer, MAX, 0);
            if (valread <= 0)
                break;
            printf("Received string is: %s\n", buffer);
            send(sd2, buffer, strlen(buffer), 0);
        }
        close(sd2);
    }

    return 0;
}