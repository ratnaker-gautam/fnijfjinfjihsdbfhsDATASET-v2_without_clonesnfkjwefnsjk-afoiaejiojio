//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>
#include <netdb.h>

#define SERVER_PORT 8080

int main() {
    struct sockaddr_in serverAddress;
    int sockfd, portno, valread, n;
    char buffer[1024];

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket creation error");
        exit(EXIT_FAILURE);
    }

    bzero((char *) &serverAddress, sizeof(serverAddress));
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_addr.s_addr = INADDR_ANY;
    serverAddress.sin_port = htons(SERVER_PORT);

    if (bind(sockfd, (struct sockaddr *) &serverAddress, sizeof(serverAddress)) == -1) {
        perror("bind error");
        exit(EXIT_FAILURE);
    }

    if (listen(sockfd, 5) == -1) {
        perror("listen error");
        exit(EXIT_FAILURE);
    }

    while (1) {
        if ((n = accept(sockfd, (struct sockaddr *) &serverAddress, (socklen_t *) &portno)) < 0) {
            perror("accept error");
            exit(EXIT_FAILURE);
        }

        printf("New connection established\n");

        while (1) {
            valread = recv(n, buffer, 1024, 0);
            if (valread == -1) {
                perror("recv error");
                exit(EXIT_FAILURE);
            }

            printf("Received: %s\n", buffer);
            sleep(1);

            if (valread == 0) {
                printf("Connection closed by remote host\n");
                break;
            }

            send(n, "Hello, client!\n", strlen("Hello, client!\n"), 0);
        }

        close(n);
    }

    return 0;
}