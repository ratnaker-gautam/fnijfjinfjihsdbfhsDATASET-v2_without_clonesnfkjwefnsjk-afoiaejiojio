//Falcon2-11B DATASET v1.0 Category: Internet Speed Test Application ; Style: visionary
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        return 1;
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error on binding");
        return 1;
    }

    listen(sockfd, 5);

    while (1) {
        portno = accept(sockfd, (struct sockaddr *) &serv_addr, (socklen_t *) &n);
        if (portno < 0) {
            perror("Error on accept");
            continue;
        }

        printf("Connection from port %d established\n", ntohs(serv_addr.sin_port));

        bzero(buffer, 1024);
        n = read(portno, buffer, 1024);
        if (n < 0) {
            perror("Error reading from socket");
            close(portno);
            continue;
        }

        buffer[n] = '\0';
        printf("Received data: %s\n", buffer);

        n = write(portno, "ACK", 3);
        if (n < 0) {
            perror("Error writing to socket");
            close(portno);
            continue;
        }

        close(portno);
    }

    close(sockfd);
    return 0;
}