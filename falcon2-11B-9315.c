//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

int main() {
    int listen_sockfd, new_socketfd, portno, n;
    struct sockaddr_in serv_addr, cli_addr;
    int yes = 1;

    /* Create socket */
    if ((listen_sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("Error creating socket");
        exit(1);
    }

    /* Bind socket to port */
    bzero((char *) &serv_addr, sizeof(serv_addr));
    portno = 12345;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);
    if (bind(listen_sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) == -1) {
        perror("Error binding");
        exit(1);
    }

    /* Listen for incoming connections */
    if (listen(listen_sockfd, 5) == -1) {
        perror("Error listening");
        exit(1);
    }

    while (1) {
        /* Accept incoming connection */
        bzero((char *) &cli_addr, sizeof(cli_addr));
        if ((new_socketfd = accept(listen_sockfd, (struct sockaddr *) &cli_addr, (socklen_t *) &n)) == -1) {
            perror("Error accepting");
            exit(1);
        }

        /* Forward requests to the original server */
        char buffer[1024];
        int n;
        while ((n = recv(new_socketfd, buffer, 1024, 0)) > 0) {
            printf("Received %d bytes: %s\n", n, buffer);
            if (send(new_socketfd, "HTTP/1.1 200 OK\r\n\r\n", 23, 0) == -1) {
                perror("Error sending response");
                exit(1);
            }
            if (send(new_socketfd, "Hello, world!\n", 13, 0) == -1) {
                perror("Error sending response");
                exit(1);
            }
        }

        /* Cleanup */
        close(new_socketfd);
    }

    return 0;
}