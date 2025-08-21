//Falcon2-11B DATASET v1.0 Category: Building a FTP Client ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 21
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, connfd;
    struct sockaddr_in servaddr, cliaddr;
    char buffer[BUFFER_SIZE];
    int n;

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <hostname>\n", argv[0]);
        exit(1);
    }

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        fprintf(stderr, "Error opening socket\n");
        exit(1);
    }

    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr(argv[1]);
    servaddr.sin_port = htons(PORT);

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        fprintf(stderr, "Error connecting to server\n");
        exit(1);
    }

    while (1) {
        bzero(buffer, BUFFER_SIZE);
        n = read(sockfd, buffer, BUFFER_SIZE - 1);
        if (n <= 0) {
            break;
        }

        buffer[n] = '\0';

        if (strcmp(buffer, "quit") == 0) {
            break;
        } else if (strcmp(buffer, "ls") == 0) {
            // TODO: Implement ls command
            printf("ls not implemented yet\n");
        } else if (strcmp(buffer, "get") == 0) {
            // TODO: Implement get command
            printf("get not implemented yet\n");
        } else if (strcmp(buffer, "put") == 0) {
            // TODO: Implement put command
            printf("put not implemented yet\n");
        } else {
            printf("Unknown command\n");
        }

        send(sockfd, "ok\n", 3, 0);
    }

    close(sockfd);
    return 0;
}