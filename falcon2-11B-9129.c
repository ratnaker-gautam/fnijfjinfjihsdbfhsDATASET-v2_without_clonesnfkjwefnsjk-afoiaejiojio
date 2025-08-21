//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[1000];
    char message[1000];

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        exit(EXIT_FAILURE);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(8888);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(EXIT_FAILURE);
    }

    if (listen(sockfd, 5) < 0) {
        perror("ERROR on listening");
        exit(EXIT_FAILURE);
    }

    while (1) {
        if ((n = accept(sockfd, (struct sockaddr *) &serv_addr, (socklen_t *) &portno)) < 0) {
            perror("ERROR on accept");
            exit(EXIT_FAILURE);
        }

        printf("Connection established with %s:%d\n", inet_ntoa(serv_addr.sin_addr), ntohs(serv_addr.sin_port));

        bzero(buffer, sizeof(buffer));
        n = recv(sockfd, buffer, sizeof(buffer), 0);

        if (n < 0) {
            perror("ERROR reading from socket");
            exit(EXIT_FAILURE);
        }

        strcpy(message, buffer);
        printf("Received: %s\n", message);

        if (strcmp(message, "close") == 0) {
            printf("Closing connection...\n");
            close(sockfd);
            break;
        }

        if (send(sockfd, buffer, sizeof(buffer), 0) < 0) {
            perror("ERROR writing to socket");
            exit(EXIT_FAILURE);
        }

        printf("Sent: %s\n", buffer);
    }

    close(sockfd);
    return 0;
}