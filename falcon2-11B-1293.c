//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: innovative
#include <stdio.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 8080

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        return 1;
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        return 1;
    }

    listen(sockfd, 5);

    while (1) {
        portno = accept(sockfd, (struct sockaddr *) &serv_addr, (socklen_t *) &n);
        if (portno < 0) {
            perror("ERROR on accept");
            return 1;
        }

        printf("Connection from port %d established\n", ntohs(serv_addr.sin_port));

        char buffer[1024];
        n = read(portno, buffer, sizeof(buffer));
        if (n < 0) {
            perror("ERROR reading from socket");
            return 1;
        }

        printf("Received data: %s\n", buffer);

        n = write(portno, "Thank you for connecting!", sizeof("Thank you for connecting!"));
        if (n < 0) {
            perror("ERROR writing to socket");
            return 1;
        }

        close(portno);
    }

    close(sockfd);
    return 0;
}