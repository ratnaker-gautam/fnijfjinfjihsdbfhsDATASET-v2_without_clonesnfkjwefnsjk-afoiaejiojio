//Falcon2-11B DATASET v1.0 Category: Smart home automation ; Style: interoperable
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <stdlib.h>

#define PORT 8080
#define BACKLOG 5

int main(int argc, char *argv[]) {
    // Create a socket
    int sockfd;
    struct sockaddr_in serv_addr;
    int opt = 1;
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        exit(1);
    }
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(1);
    }
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }
    listen(sockfd, BACKLOG);
    int connfd = accept(sockfd, NULL, NULL);
    if (connfd < 0) {
        perror("ERROR on accept");
        exit(1);
    }
    printf("Connection from %s:%d\n", inet_ntoa(serv_addr.sin_addr), ntohs(serv_addr.sin_port));
    char buf[1024];
    while (1) {
        int n = read(connfd, buf, sizeof(buf) - 1);
        if (n < 0) {
            perror("ERROR reading from socket");
            exit(1);
        }
        buf[n] = '\0';
        if (strcmp(buf, "exit\n") == 0) {
            close(connfd);
            break;
        }
        write(connfd, buf, strlen(buf));
    }
    return 0;
}