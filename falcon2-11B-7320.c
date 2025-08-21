//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFSIZE 1024

int main()
{
    int sockfd, valread, portno, n;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFSIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket creation error");
        exit(EXIT_FAILURE);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("binding error");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    while (1) {
        cli_addr.sin_family = AF_INET;
        cli_addr.sin_addr.s_addr = INADDR_ANY;
        cli_addr.sin_port = htons(portno);
        valread = sizeof(cli_addr);

        n = accept(sockfd, (struct sockaddr *) &cli_addr, &valread);
        if (n < 0) {
            perror("accept error");
            exit(EXIT_FAILURE);
        }

        printf("Client connected\n");
        bzero(buffer, BUFFSIZE);
        n = read(n, buffer, BUFFSIZE);
        if (n < 0) {
            perror("read error");
            exit(EXIT_FAILURE);
        }

        printf("Received: %s\n", buffer);

        n = write(n, "Hello, World!\n", 13);
        if (n < 0) {
            perror("write error");
            exit(EXIT_FAILURE);
        }

        printf("Sent: Hello, World!\n");
        close(n);
    }

    close(sockfd);
    return 0;
}