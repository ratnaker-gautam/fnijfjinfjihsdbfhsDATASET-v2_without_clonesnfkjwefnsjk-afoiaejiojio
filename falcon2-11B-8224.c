//Falcon2-11B DATASET v1.0 Category: Networking ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sockfd, new_connfd, addrlen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];
    char message[100];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        return 1;
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        return 1;
    }

    listen(sockfd, 5);

    while (1) {
        new_connfd = accept(sockfd, (struct sockaddr *) &cli_addr, &addrlen);
        if (new_connfd < 0) {
            perror("accept");
            continue;
        }

        printf("New connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while (1) {
            bzero(buffer, 1024);
            if (recv(new_connfd, buffer, 1024, 0) < 0) {
                perror("recv failed");
                break;
            }
            if (strstr(buffer, "quit")!= NULL) {
                break;
            }
            printf("Received: %s\n", buffer);
            sprintf(message, "Message: %s", buffer);
            send(new_connfd, message, strlen(message), 0);
        }
        printf("Connection closed\n");
        close(new_connfd);
    }

    close(sockfd);
    return 0;
}