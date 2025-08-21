//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    portno = 12345;

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    listen(sockfd, 3);

    if ((n = accept(sockfd, NULL, NULL)) < 0) {
        perror("ERROR on accept");
        exit(1);
    }

    printf("Connection established!\n");

    while (1) {
        char buffer[256];
        bzero(buffer, sizeof(buffer));

        n = read(n, buffer, sizeof(buffer));
        if (n < 0) {
            perror("ERROR reading from socket");
            exit(1);
        }

        printf("Received: %s\n", buffer);

        send(n, "Thank you for connecting!", strlen("Thank you for connecting!"), 0);

        bzero(buffer, sizeof(buffer));
        n = write(n, buffer, sizeof(buffer));
        if (n < 0) {
            perror("ERROR writing to socket");
            exit(1);
        }

        printf("Sent: %s\n", buffer);
    }

    close(sockfd);
    return 0;
}