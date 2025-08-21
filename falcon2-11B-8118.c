//Falcon2-11B DATASET v1.0 Category: Firewall ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 8080
#define MAXLINE 1024
#define MAXCLIENTS 5

int main() {
    int sockfd, portno, new_fd, clilen;
    char buffer[MAXLINE], s_buffer[MAXLINE];
    struct sockaddr_in serv_addr;
    struct sockaddr_in cli_addr;
    int n;

    if ( (sockfd = socket(AF_INET, SOCK_STREAM, 0)) == 0 ) {
        perror("socket");
        exit(1);
    }

    memset((char *) &serv_addr, '0', sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    listen(sockfd, MAXCLIENTS);

    while(1) {
        clilen = sizeof(cli_addr);
        new_fd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (new_fd < 0) {
            perror("accept");
            exit(1);
        }

        printf("New connection\n");
        while (1) {
            n = read(new_fd, buffer, MAXLINE);
            if (n < 0) {
                perror("read");
                exit(1);
            } else if (n == 0) {
                printf("Client disconnected\n");
                close(new_fd);
                break;
            }
            send(new_fd, "HTTP/1.1 200 OK\r\n\r\nHello, World!\r\n", 55, 0);
        }
    }

    close(sockfd);
    return 0;
}